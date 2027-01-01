/* Win tip-cold dual-ABI trampoline for lexer_next_buf_into.
 * Callers pass *Lexer (Type A bridge: rdx=r8=&Lex, r9=data, stack=len;
 * Type B parse_into: rdx=&Lex, r8=data, r9=len).
 *
 * The pure-asm tip emitted by the current Windows product dereferences
 * rdx as *Lexer and reads data in r8 and len in r9 (w1545: a 9-16 byte
 * named struct is passed by reference). An older tip expected SysV
 * by-value homes; peeling to that form makes the current tip load
 * (%rdx) from lex.pos, which is 0 at the first token, and the compiler
 * faults before the parse.
 *
 * Normalize Type A to rdx=&Lex, r8=data, r9=len, then call the tip.
 * Do not split the Lexer into pos and line|col.
 *
 * Discriminant: rdx==r8 → Type A (both &Lex). Do NOT use r9>=0x10000 —
 * Type B len for large tip monofiles (e.g. backend_call_dispatch.x
 * 432162 bytes) exceeds 64KiB and was misclassified as Type A.
 * Frame 0x40 keeps 16-byte align after push and keeps the Type A 5th
 * arg at 0x30(%rbp).
 * PLATFORM: WINDOWS|X86_64.
 */
	.text
	.globl lexer_next_buf_into
	.def lexer_next_buf_into; .scl 2; .type 32; .endef
	.globl lexer_next_buf_into_tip
	.p2align 4
lexer_next_buf_into:
	pushq %rbp
	movq %rsp, %rbp
	subq $0x40, %rsp
	cmpq %r8, %rdx
	jne .Ltype_b
	/* Type A: rdx=r8=&Lex, r9=data, 0x30(%rbp)=len. */
	movq %r9, %r8
	movslq 0x30(%rbp), %r9
.Ltype_b:
	/* Both types: rdx=&Lex, r8=data, r9=len. The tip reads that form. */
	call lexer_next_buf_into_tip
	addq $0x40, %rsp
	popq %rbp
	ret
