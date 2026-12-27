/* knife256/10.2 twin of lex_next_buf_into_peel_a64.s.
 * The Nov 5 aside rewrites lexer_next_buf_into and lexer_next_into in .x
 * before typeck, and it aborts on a by-value 16-byte lexer at this call.
 * parser_asm_lex_peel_win64 is the name it leaves alone. One jmp keeps
 * the Win64 pointer-plus-length frame for rt_lexer_next_buf_into_win_fix.s.
 * Not assembled on Darwin or Linux. PLATFORM: WINDOWS x86_64 COFF.
 */
	.text
	.globl parser_asm_lex_peel_win64
	.def parser_asm_lex_peel_win64; .scl 2; .type 32; .endef
	.p2align 4
parser_asm_lex_peel_win64:
	jmp lexer_next_buf_into
