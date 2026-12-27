/* MinGW errno cell for the glibc name runtime_asm_io_stubs.x still
 * references when the Windows asm object is built. Not linked into
 * xlang_asm. g05 writes win_errno_location.o and the user ld tail
 * pushes it before -lmsvcrt. PLATFORM: WINDOWS. */
extern int *_errno(void);
int *__errno_location(void) { return _errno(); }
