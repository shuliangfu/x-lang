/* Win tip Soft Cap: lexer_next_into forwards the Win64 pointer ABI.
 *
 * The current pure-asm lexer_next_impl dereferences rdx as *Lexer and
 * takes the u8[] in r8 (w1545 by-reference). Callers already pass
 * rcx=out, rdx=*Lexer, r8=*SliceU8. Unpacking those homes into pos and
 * line|col makes the impl load through lex.pos and fault.
 * PLATFORM: WINDOWS|X86_64
 */
	.text
	.globl lexer_next_into
	.def lexer_next_into; .scl 2; .type 32; .endef
	.extern lexer_next_impl

	.p2align 4
lexer_next_into:
	jmp	lexer_next_impl
