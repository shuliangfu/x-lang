/* Win tip Soft Cap: lexer_next_into dual-ABI shim (DIG 2026-11-09; s245).
 *
 * Host-cc Soft Cap passes a 16-byte Lexer by pointer (Win64 aggregate):
 *   rcx=out, rdx=*Lexer, r8=*SliceU8
 * Pure-asm callers pass Lexer by value:
 *   rcx=out, rdx=lex.pos, r8=line|col, r9=*SliceU8
 *
 * Heuristic: rdx >= 0x10000 => pointer ABI. A source pos past 64KiB is
 * misread as a pointer; that limit is the existing s245 check.
 *
 * The linked lexer_next_impl stores rdx into the result as pos and reads
 * the slice length from 8(%r9). It does not dereference rdx. Feeding it
 * the Lexer pointer makes pos a stack address, so the EOF test (pos >= len)
 * is always true and the first token kind stays wrong.
 * Unpack the pointer form into the by-value homes, then jump.
 * PLATFORM: WINDOWS|X86_64
 */
	.text
	.globl lexer_next_into
	.def lexer_next_into; .scl 2; .type 32; .endef
	.extern lexer_next_impl

	.p2align 4
lexer_next_into:
	cmpq	$0x10000, %rdx
	jb	.Lbyval
	/* pointer ABI → pos, line|col, slice */
	movq	%r8, %r9
	movq	8(%rdx), %r8
	movq	(%rdx), %rdx
.Lbyval:
	jmp	lexer_next_impl
