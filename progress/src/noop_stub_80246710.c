/**
 * Empty stub that returns immediately and does nothing. game_main_loop calls it once per frame only
 * when gSystemFlags bit 0x400 is set, between the debug heap HUD (flag 1) and the TLB timing stats
 * (flag 0x10); in this build it is a placeholder/hook with no effect.
 */
void noop_stub_80246710(void) {}

