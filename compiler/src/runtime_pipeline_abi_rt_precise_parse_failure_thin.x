// Documentation twin of runtime_pipeline_abi_rt_precise_parse_failure_thin.c
// (host-gcc of typool runtime_report_precise_parse_failure_if_known).
// Product typool drops n=src_len and fail_at_token_kind_buf; always return 0.
// Host-cc restores the STRING(130) precise gate. Non-130 remains unknown fallback.
// Do not re-fold s348 rt_cp_diag / s349 validate.
