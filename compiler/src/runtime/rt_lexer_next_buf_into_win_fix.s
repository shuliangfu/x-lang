/* Win tip-cold dual-ABI trampoline for lexer_next_buf_into.
 * Callers pass *Lexer (Type A bridge: rdx=r8=&Lex, r9=data, stack=len;
 * Type B parse_into: rdx=&Lex, r8=data, r9=len).
 *
 * The pure-asm tip (lexer.x lowered by this bootstrap, then renamed to
 * lexer_next_buf_into_tip) is SysV by-value:
 *   rdx = lex.pos, r8 = line|col, r9 = data, 5th stack arg = len.
 * It forwards those two eightbytes into lexer_next_impl and copies r9
 * into the slice data word. A pointer-shaped rdx is stored as pos, the
 * real source pointer is stored as line|col, and the product parse
 * reports P001 / XP003 with num_funcs == 0.
 *
 * An earlier revision forwarded the pointer form unchanged because a
 * previous baked tip dereferenced (%rdx). That tip is not the one this
 * pure-asm object exports. Peel after both caller shapes have been
 * normalized to rdx=&Lex, r8=data, r9=len.
 *
 * Discriminant: rdx==r8 → Type A (both &Lex). Do NOT use r9>=0x10000 —
 * Type B len for large tip monofiles (e.g. backend_call_dispatch.x
 * 432162 bytes) exceeds 64KiB and was misclassified as Type A.
 * Frame 0x40 keeps 16-byte align after push (0x40≡0 mod 16) and keeps
 * the Type A 5th arg at 0x30(%rbp). The peeled len is stored at
 * 0x20(%rsp), which the tip reads as 0x30(%rbp) after its push %rbp.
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
	/* Both types: rdx=&Lex, r8=data, r9=len. Peel to SysV by-value. */
	movq (%rdx), %r10
	movq 8(%rdx), %r11
	movq %r9, 0x20(%rsp)
	movq %r8, %r9
	movq %r11, %r8
	movq %r10, %rdx
	call lexer_next_buf_into_tip
	addq $0x40, %rsp
	popq %rbp
	ret
