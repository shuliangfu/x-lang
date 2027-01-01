/* Win tip-cold: lexer_next_punct_into dig_min puncts, natural Token layout.
 *
 * Pure-asm lexer_next_body_into (PLATFORM: WINDOWS|X86_64) now calls with
 * the w1545 by-reference form:
 *   rcx = *LexerResult
 *   rdx = *Lexer
 *   r8  = *SliceU8 {data, length}
 *   r9  = c
 * The older SysV by-value call left pos in rdx and the slice pointer in
 * r9. This leaf still owns the symbol because the pure-asm punct body
 * was not a safe winner. Load pos, data, length, and c from the pointer
 * form before the scan. Dereferencing the old by-value rdx would fault.
 *
 * Line/col match advance_one from lexer_init (line 1, col 1) over data[0, pos).
 * The same buffer keeps the cursor from the previous punct. A later pos
 * counts only the gap. A new buffer, or a pos that moved backward, counts
 * from byte 0 once. Walking every punct from byte 0 is quadratic.
 * A byte of 10 bumps line and sets col to 1. Any other byte bumps col.
 * The punct itself is not a newline. pos and col advance by the bytes
 * consumed: 1, or 2/3 when the next source bytes complete the operator.
 *
 * Writes next_lex@0, tok@16 (kind@0 line@4 col@8 of product Token),
 * token_start@64. tipU peek_kind reads kind at +0x10 of the result buffer
 * (= tok.kind).
 *
 * Kind numbers match lexer.x lexer_next_punct_into, including the second
 * and third source bytes. A kind of 0 for '+' / '-' / '==' made the
 * function parse fail, the module stayed at num_funcs=0, and -c reported
 * CG002 on an empty object. '*' (42 → 98) was already mapped, so multiply
 * still compiled.
 * A byte that matches none of the arms is not a token. lexer.x calls
 * lexer_note_illegal_char and emits kind 0. Committing kind 0 without
 * that note leaves the sticky flag clear, so the driver codegens the
 * broken module and the lexer gate sees CG002 instead of L003.
 * '#' (35) is the exception. lexer_try_cfg_attr_into owns `#[cfg]`.
 * When that try returns 0, the old leaf committed kind 0 and the
 * driver kept scanning, which is how std/io/backend.x still parsed.
 * Noting '#' fails examples/hello.x at that cfg line. '$' and every
 * other unmatched byte still call the note.
 * PLATFORM: WINDOWS|X86_64.
 */
	.text
	.globl lexer_next_punct_into
	.def lexer_next_punct_into; .scl 2; .type 32; .endef

	.p2align 4
lexer_next_punct_into:
	/* Read c, the slice, and pos before the pushes.
	 * Win64 nonvolatile: rbx/r12 plus rdi/rsi/r14/r15 (kind, count, peeks).
	 * rdx stays the scan cursor: the commit path stores the next pos from it.
	 */
	movzbl	%r9b, %r11d			/* c */
	movq	(%r8), %r10			/* data */
	movq	8(%r8), %r9			/* length */
	movq	(%rdx), %rdx			/* pos */
	pushq	%r12
	pushq	%rbx
	pushq	%r14
	pushq	%r15
	pushq	%rsi
	pushq	%rdi
	movq	%r10, %r12			/* data */
	movq	%r11, %rbx			/* c */
	cmpq	punct_cache_ptr(%rip), %r12
	jne	.Lscan_reset
	cmpq	punct_cache_len(%rip), %r9
	jne	.Lscan_reset
	cmpq	punct_cache_pos(%rip), %rdx
	jb	.Lscan_reset
	movq	punct_cache_pos(%rip), %rax
	movl	punct_cache_line(%rip), %r10d
	movl	punct_cache_col(%rip), %r11d
	jmp	.Lscan_cmp
.Lscan_reset:
	xorl	%eax, %eax			/* i */
	movl	$1, %r10d			/* line */
	movl	$1, %r11d			/* col */
	jmp	.Lscan_cmp
.Lscan_byte:
	movzbl	(%r12,%rax), %r8d
	incq	%rax
	cmpb	$10, %r8b
	jne	.Lscan_col
	incl	%r10d
	movl	$1, %r11d
	jmp	.Lscan_cmp
.Lscan_col:
	incl	%r11d
.Lscan_cmp:
	cmpq	%rdx, %rax			/* i < pos */
	jae	.Lscan_done
	cmpq	%r9, %rax			/* i < length */
	jb	.Lscan_byte
.Lscan_done:
	/* Remember line/col at this pos. The next punct on this buffer
	 * counts only the bytes after it. */
	movq	%r12, punct_cache_ptr(%rip)
	movq	%r9, punct_cache_len(%rip)
	movq	%rdx, punct_cache_pos(%rip)
	movl	%r10d, punct_cache_line(%rip)
	movl	%r11d, punct_cache_col(%rip)
	/* r12=data r9=len rdx=pos rbx=c r10d=line r11d=col rcx=out.
	 * Peek data[pos+1] and data[pos+2] before the pops drop data.
	 * r14d = next byte or 0. r15d = byte after that or 0.
	 */
	xorl	%r14d, %r14d
	leaq	1(%rdx), %rax
	cmpq	%r9, %rax
	jae	.Lno1
	movzbl	(%r12,%rax), %r14d
.Lno1:
	xorl	%r15d, %r15d
	leaq	2(%rdx), %rax
	cmpq	%r9, %rax
	jae	.Lno2
	movzbl	(%r12,%rax), %r15d
.Lno2:
	movq	%rdx, %rax			/* pos */
	movl	%r11d, %r8d			/* col0 */
	movl	$1, %esi			/* bytes consumed */
	xorl	%edi, %edi			/* kind */
	cmpb	$40, %bl
	jne	.Lp_rparen
	movl	$82, %edi
	jmp	.Lcommit
.Lp_rparen:
	cmpb	$41, %bl
	jne	.Lp_lbrace
	movl	$83, %edi
	jmp	.Lcommit
.Lp_lbrace:
	cmpb	$123, %bl
	jne	.Lp_rbrace
	movl	$84, %edi
	jmp	.Lcommit
.Lp_rbrace:
	cmpb	$125, %bl
	jne	.Lp_lbrack
	movl	$85, %edi
	jmp	.Lcommit
.Lp_lbrack:
	cmpb	$91, %bl
	jne	.Lp_rbrack
	movl	$86, %edi
	jmp	.Lcommit
.Lp_rbrack:
	cmpb	$93, %bl
	jne	.Lp_comma
	movl	$87, %edi
	jmp	.Lcommit
.Lp_comma:
	cmpb	$44, %bl
	jne	.Lp_colon
	movl	$90, %edi
	jmp	.Lcommit
.Lp_colon:
	cmpb	$58, %bl
	jne	.Lp_semi
	movl	$91, %edi
	jmp	.Lcommit
.Lp_semi:
	cmpb	$59, %bl
	jne	.Lp_dot
	movl	$95, %edi
	jmp	.Lcommit
.Lp_dot:
	cmpb	$46, %bl
	jne	.Lp_plus
	movl	$92, %edi
	cmpb	$46, %r14b
	jne	.Lcommit
	cmpb	$46, %r15b
	jne	.Lcommit
	movl	$94, %edi
	movl	$3, %esi
	jmp	.Lcommit
.Lp_plus:
	cmpb	$43, %bl
	jne	.Lp_minus
	movl	$96, %edi
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$106, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_minus:
	cmpb	$45, %bl
	jne	.Lp_star
	movl	$97, %edi
	cmpb	$62, %r14b
	jne	.Lp_minus_eq
	movl	$88, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_minus_eq:
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$107, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_star:
	cmpb	$42, %bl
	jne	.Lp_slash
	movl	$98, %edi
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$108, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_slash:
	cmpb	$47, %bl
	jne	.Lp_percent
	movl	$99, %edi
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$109, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_percent:
	cmpb	$37, %bl
	jne	.Lp_caret
	movl	$100, %edi
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$110, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_caret:
	cmpb	$94, %bl
	jne	.Lp_tilde
	movl	$103, %edi
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$113, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_tilde:
	cmpb	$126, %bl
	jne	.Lp_amp
	movl	$116, %edi
	jmp	.Lcommit
.Lp_amp:
	cmpb	$38, %bl
	jne	.Lp_pipe
	movl	$101, %edi
	cmpb	$38, %r14b
	jne	.Lp_amp_eq
	movl	$124, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_amp_eq:
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$111, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_pipe:
	cmpb	$124, %bl
	jne	.Lp_lt
	movl	$102, %edi
	cmpb	$124, %r14b
	jne	.Lp_pipe_eq
	movl	$125, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_pipe_eq:
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$112, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_lt:
	cmpb	$60, %bl
	jne	.Lp_gt
	movl	$120, %edi
	cmpb	$61, %r14b
	jne	.Lp_shl
	movl	$122, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_shl:
	cmpb	$60, %r14b
	jne	.Lcommit
	movl	$104, %edi
	movl	$2, %esi
	cmpb	$61, %r15b
	jne	.Lcommit
	movl	$114, %edi
	movl	$3, %esi
	jmp	.Lcommit
.Lp_gt:
	cmpb	$62, %bl
	jne	.Lp_bang
	movl	$121, %edi
	cmpb	$61, %r14b
	jne	.Lp_shr
	movl	$123, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_shr:
	cmpb	$62, %r14b
	jne	.Lcommit
	movl	$105, %edi
	movl	$2, %esi
	cmpb	$61, %r15b
	jne	.Lcommit
	movl	$115, %edi
	movl	$3, %esi
	jmp	.Lcommit
.Lp_bang:
	cmpb	$33, %bl
	jne	.Lp_question
	movl	$126, %edi
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$119, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_question:
	cmpb	$63, %bl
	jne	.Lp_at
	movl	$127, %edi
	jmp	.Lcommit
.Lp_at:
	cmpb	$64, %bl
	jne	.Lp_hash
	movl	$129, %edi
	jmp	.Lcommit
.Lp_hash:
	cmpb	$35, %bl
	jne	.Lp_eq
	/* edi is already 0 and esi is already 1. Same commit as the
	 * pre-L003 fallthrough, so a missed #[cfg] does not sticky-fail. */
	jmp	.Lcommit
.Lp_eq:
	cmpb	$61, %bl
	jne	.Lillegal
	movl	$117, %edi
	cmpb	$62, %r14b
	jne	.Lp_eqeq
	movl	$89, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lp_eqeq:
	cmpb	$61, %r14b
	jne	.Lcommit
	movl	$118, %edi
	movl	$2, %esi
	jmp	.Lcommit
.Lillegal:
	/* rcx/rdx/r8/r10/r11 are volatile. line is r10d, col is r11d,
	 * both still the caret of this byte (commit advances after). */
	pushq	%rcx
	pushq	%r8
	pushq	%r10
	pushq	%r11
	pushq	%rdx
	movl	%r10d, %ecx
	movl	%r11d, %edx
	subq	$32, %rsp
	call	lexer_note_illegal_char
	addq	$32, %rsp
	popq	%rdx
	popq	%r11
	popq	%r10
	popq	%r8
	popq	%rcx
	movq	%rdx, %rax
	movl	$1, %esi
	xorl	%edi, %edi
.Lcommit:
	addl	%esi, %r11d			/* col += n */
	movslq	%esi, %rsi
	addq	%rsi, %rax			/* pos += n */
	movq	%rax, (%rcx)
	movl	%r10d, 8(%rcx)
	movl	%r11d, 12(%rcx)
	movq	$0, 16(%rcx)
	movq	$0, 24(%rcx)
	movq	$0, 32(%rcx)
	movq	$0, 40(%rcx)
	movq	$0, 48(%rcx)
	movq	$0, 56(%rcx)
	movl	%edi, 16(%rcx)
	movl	%r10d, 20(%rcx)
	movl	%r8d, 24(%rcx)
	subq	%rsi, %rax			/* token_start = pos - n */
	movq	%rax, 64(%rcx)
	popq	%rdi
	popq	%rsi
	popq	%r15
	popq	%r14
	popq	%rbx
	popq	%r12
	ret

	.bss
	.align	8
punct_cache_ptr:
	.zero	8
punct_cache_len:
	.zero	8
punct_cache_pos:
	.zero	8
punct_cache_line:
	.zero	4
punct_cache_col:
	.zero	4
