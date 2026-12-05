/* s333: Darwin product diag_io_fputs correctly uses fd+1 + write, but
 * SEGV on stale/unmapped s in the strlen ldrb. After s332, build -E
 * reaches smoke_summary; diag_ctx_get_file returns ~0x89cd320
 * (non-readable); fprint_loc passes it as file → EXC_BAD_ACCESS.
 * Same class as existing Win rt_diag_io_fputs_win_fix (stale s guard).
 * Authority diag_thin.x:1643. Broken T ~456B → whole-function Darwin
 * host-cc LINK_WINNERS first-wins with readable-cstr guard.
 * Note: Darwin mincore alone is insufficient (returns 0 on some
 * non-readable mappings); use mach_vm_region VM_PROT_READ.
 * Do not invent check CHK001 as this UNIQUE. Do not unwind s285,
 * s295 G.7, s307-s332. Does not claim -E green / real emit.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <mach/mach.h>
#include <mach/mach_vm.h>

#if defined(__APPLE__)

static int darwin_page_readable(const void *p) {
  mach_vm_address_t addr;
  mach_vm_size_t size;
  natural_t depth;
  vm_region_basic_info_data_64_t info;
  mach_msg_type_number_t count;
  mach_port_t object_name;
  kern_return_t kr;
  addr = (mach_vm_address_t)(uintptr_t)p;
  size = 0;
  depth = 0;
  count = VM_REGION_BASIC_INFO_COUNT_64;
  object_name = MACH_PORT_NULL;
  kr = mach_vm_region(mach_task_self(), &addr, &size, VM_REGION_BASIC_INFO_64,
                      (vm_region_info_t)&info, &count, &object_name);
  if (kr != KERN_SUCCESS)
    return 0;
  if ((mach_vm_address_t)(uintptr_t)p < addr)
    return 0;
  if ((mach_vm_address_t)(uintptr_t)p >= addr + size)
    return 0;
  if ((info.protection & VM_PROT_READ) == 0)
    return 0;
  return 1;
}

/* Reject null / low / non-readable cstr before strlen/write.
 * Mirrors Win VirtualQuery guard. */
static int darwin_readable_cstr(const char *s) {
  const char *p;
  size_t n;
  if (!s)
    return 0;
  if ((uintptr_t)s < 0x10000ull)
    return 0;
  p = s;
  for (n = 0; n < 1048576u; n++) {
    if ((n % 4096u) == 0) {
      if (!darwin_page_readable(p))
        return 0;
    }
    if (*p == 0)
      return 1;
    p++;
  }
  return 0;
}

static int darwin_diag_fd(uint8_t *o) {
  uintptr_t bits;
  int fd;
  if (!o)
    return -1;
  bits = (uintptr_t)o;
  /* Tip/thin: stderr=3, stdout=2, stdin=1 (fd + 1). */
  if (bits < 0x10000ull) {
    fd = (int)bits - 1;
    return fd >= 0 ? fd : -1;
  }
  if ((FILE *)o == stderr)
    return 2;
  if ((FILE *)o == stdout)
    return 1;
  if ((FILE *)o == stdin)
    return 0;
  return -1;
}

int diag_io_fputs(const char *s, uint8_t *o) {
  int fd;
  size_t n;
  ssize_t w;
  if (!s)
    s = "";
  if (!darwin_readable_cstr(s))
    return EOF;
  fd = darwin_diag_fd(o);
  if (fd < 0)
    return EOF;
  n = strlen(s);
  if (n == 0)
    return 0;
  if (n > 0x7fffffffu)
    n = 0x7fffffffu;
  w = write(fd, s, n);
  return (w == (ssize_t)n) ? 0 : EOF;
}
#endif
