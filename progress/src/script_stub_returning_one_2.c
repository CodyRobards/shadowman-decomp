/**
 * Table-dispatched script stub that does nothing and always returns 1.
 * Second instance of script_stub_returning_one (0x802D3788), sitting
 * between set_flag_7f_once and check_and_start_level_entry in the
 * predicate/action cluster; as a predicate it reads as always-true.
 * No direct callers are known, so its exact script slot is unidentified.
 */
s32 script_stub_returning_one_2(void) {
    return 1;
}
