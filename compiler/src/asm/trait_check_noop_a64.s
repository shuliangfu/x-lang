/* Cap tip LINK_WINNER: hoist trait defaults, then scan the stashed
 * source into g_fn_bound_* so `T: Trait` grants `x.method()` inside
 * the generic body. Do NOT call xlang_generic_bound_check_c — that
 * is the L003 site check. Do NOT tail into glue_dead: the .x caller
 * packs stack i32s so scan sees len as the data pointer (FAR=0x72).
 * This asm passes the real stash pointer in x0 and the length in w1.
 * A stash below 0x10000 is the const-import poison pointer; skip it.
 * PLATFORM: MACOS|ARM64.
 */
	.text
	.align 2
	.globl _xlang_trait_check_impls_complete_c
_xlang_trait_check_impls_complete_c:
	stp	x29, x30, [sp, #-16]!
	mov	x29, sp
	bl	_xlang_skip_hoist_default_methods_c
	adrp	x0, _g_w439_src_data@PAGE
	ldr	x0, [x0, _g_w439_src_data@PAGEOFF]
	adrp	x1, _g_w439_src_len@PAGE
	ldr	w1, [x1, _g_w439_src_len@PAGEOFF]
	cmp	x0, #0x10000
	b.lo	1f
	cmp	w1, #0
	b.le	1f
	bl	_xlang_generic_bound_scan_c
1:
	mov	w0, #0
	ldp	x29, x30, [sp], #16
	ret
