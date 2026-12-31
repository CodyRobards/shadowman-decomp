/**
 * Table-dispatched script stub that does nothing and always returns 1.
 * It sits in the predicate/action cluster between the empty stub at
 * 0x802D3780 and play_sound_1f_once, counterpart to the nearby
 * script_stub_returning_zero; as a predicate it reads as always-true.
 * No direct callers are known, so its exact script slot is unidentified.
 */
s32 script_stub_returning_one(void) {
    return 1;
}
