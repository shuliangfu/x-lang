// Documentation twin of runtime_pipeline_abi_rt_lib_roots_from_key_thin.c
// (host-gcc of typool driver_lib_roots_from_key).
// Product typool from_key drops emit_lib_root_count; n stays 0 → always
// "." / return 1. Host-cc twin restores count + row fill via emit
// len/copy. Do not invent -L stubs. Do not re-fold s349/s348/s344.
