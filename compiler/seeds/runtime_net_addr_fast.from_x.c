/* seeds/runtime_net_addr_fast.from_x.c — G-02f-20 product TU
 * G-02f-102 helper gates.
 * Product: ../std/net/net_addr_fast.o.
 * w1095: Darwin arm64 product body is src/asm/runtime_net_addr_fast.x
 * plus src/asm/runtime_net_addr_fast_darwin.x (pure asm, then ld -r).
 * Linux, Windows, and the pure-asm-fault backup stay this C seed.
 * PLATFORM: SHARED seed; MACOS|DARWIN arm64 prefers the .x pair.
 */
#include <stdint.h>
#include <string.h>

#if defined(_WIN32) || defined(_WIN64)
#include <winsock2.h>
#include <ws2tcpip.h>
typedef int xlang_socklen_t;
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
typedef socklen_t xlang_socklen_t;
#endif

/* thin+rest 切割：thin 部分（net_sockaddr_in_pack_addr_port_c）由 .x 提供，
 * rest 模式下跳过编译避免重复定义。rest 部分（net_tcp/udp_* 4 函数）始终编译。
 * 宏边界：XLANG_RUNTIME_NET_ADDR_FAST_FROM_X
 * 语义差异：.x 用手动字节解析（无 libc 依赖）；seed 用 struct cast + ntohl/ntohs（libc 依赖）。两者语义等价。
 * rest 跨调用依赖：net_tcp_local/peer_addr_c 调用 net_sockaddr_in_pack_addr_port_c（thin 提供）。 */
#ifndef XLANG_RUNTIME_NET_ADDR_FAST_FROM_X
/* PLATFORM: WINDOWS — host-cc of this seed does not pass FROM_X, and the
 * thin .x is CG002, so the pack body has to live here. Linux and Darwin
 * compile runtime_net_addr_fast.x under FROM_X and must not see this
 * definition. Layout matches that .x: port at bytes 2..3, addr at 4..7.
 */
int64_t net_sockaddr_in_pack_addr_port_c(uint8_t *sin_ptr) {
    uint32_t port;
    uint32_t addr;
    if (sin_ptr == 0)
        return 0;
    port = ((uint32_t)sin_ptr[2] << 8) | (uint32_t)sin_ptr[3];
    port &= 65535u;
    addr = ((uint32_t)sin_ptr[4] << 24) | ((uint32_t)sin_ptr[5] << 16)
         | ((uint32_t)sin_ptr[6] << 8) | (uint32_t)sin_ptr[7];
    return ((int64_t)addr << 32) | (int64_t)port;
}
#else
/* rest 模式：thin 函数由 .x 提供，extern 声明供 rest 部分调用 */
extern int64_t net_sockaddr_in_pack_addr_port_c(uint8_t *sin_ptr);
#endif /* XLANG_RUNTIME_NET_ADDR_FAST_FROM_X */


int64_t net_tcp_local_addr_c(int32_t fd) {
    struct sockaddr_in sa;
    xlang_socklen_t len = (xlang_socklen_t)sizeof(sa);
    if (getsockname(fd, (struct sockaddr *)(void *)&sa, &len) != 0)
        return (int64_t)-1;
    return net_sockaddr_in_pack_addr_port_c((uint8_t *)(void *)&sa);
}

int64_t net_tcp_peer_addr_c(int32_t fd) {
    struct sockaddr_in sa;
    xlang_socklen_t len = (xlang_socklen_t)sizeof(sa);
    if (getpeername(fd, (struct sockaddr *)(void *)&sa, &len) != 0)
        return (int64_t)-1;
    return net_sockaddr_in_pack_addr_port_c((uint8_t *)(void *)&sa);
}

/* 【Why 根源】asm codegen 对 `p_family[0] = AF_INET as u16` 等 u16 间接 store 会错发 64 位 store；
 * TCP/UDP listen/bind 须走 C 实现以保证 sa_family/sin_port/sin_addr 正确。
 * 从 net_import_alias.c 迁入（F-闭合消除 *_import_alias.c 命名）。
 * 【Invariant】sin 指向至少 16 字节可写缓冲（sizeof(sockaddr_in)==16）；addr_u32 为主机序。
 * 【Asm/Perf】htonl/htons 编译为单条 bswap 指令（x86）或 rev（ARM）。 */
void net_tcp_set_addr_port_buf_c(uint8_t *sin, uint32_t addr_u32, uint32_t port_u32) {
    struct sockaddr_in *sa = (struct sockaddr_in *)(void *)sin;
    /* PLATFORM: WINDOWS — Winsock bind rejects a sockaddr whose sin_zero
     * is stack garbage. The caller passes a 16-byte buffer.
     */
    memset(sa, 0, sizeof(*sa));
    sa->sin_family = AF_INET;
    sa->sin_port = htons((uint16_t)(port_u32 & 0xffffu));
    sa->sin_addr.s_addr = htonl(addr_u32);
}

/* 【Why 根源】与 net_tcp_set_addr_port_buf_c 相同布局；UDP bind/sendto 共用。 */
void net_udp_set_addr_port_buf_c(uint8_t *sin, uint32_t addr_u32, uint32_t port_u32) {
    net_tcp_set_addr_port_buf_c(sin, addr_u32, port_u32);
}
