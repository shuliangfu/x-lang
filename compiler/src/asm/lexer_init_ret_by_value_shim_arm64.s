/* note743y.6.22 + s338 dual-ABI.
 * Ret-by-value: Lexer in x0+x1 (pos=0, line=1, col=1).
 * Out-ptr: write those 16 bytes through x0 only when x0 is a stack
 * slot within 64KB above SP. Callers then keep the registers.
 * The old 33-bit window matched every pointer below 8GB. On this
 * Darwin heap the source buffer ("function main") is in that window,
 * so the store wiped the keyword and the link reported no _main.
 * PLATFORM: MACOS arm64. The non-Apple body is the previous floor.
 * Linux x86_64 uses the sibling shim.
 */
#if defined(__APPLE__)
	.globl	_lexer_init
	.p2align	2
_lexer_init:
	mov	x2, x0
	mov	x0, #0
	mov	x1, #0x100000001
	cbz	x2, 1f
	mov	x3, sp
	sub	x3, x2, x3
	cmp	x3, #0x10000
	b.hs	1f
	str	x0, [x2]
	str	x1, [x2, #8]
1:
	ret
#else
	.globl	lexer_init
	.p2align	2
lexer_init:
	mov	x2, x0
	mov	x0, #0
	mov	x1, #0x100000001
	cbz	x2, 1f
	mov	x3, sp
	sub	x3, x3, #128
	cmp	x2, x3
	b.lo	1f
	str	x0, [x2]
	str	x1, [x2, #8]
1:
	ret
#endif
