/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
void spawn_effect_from_body(f32, f32, f32); /* matched callee */
/**
 * Table-dispatched wrapper (no direct callers) spawning the body effect at fixed local offsets: localX
 * and dropY load from ROM constants in the unloaded data segment at 0x214BC4/0x214BC8, localZ is
 * 55.0f. Fourth in the spawn_body_effect_variant sequence; variants 1-3 use the preceding constant
 * pairs with localZ 65.0f.
 */
void spawn_body_effect_variant_4(void) {
    spawn_effect_from_body(*(f32 *)0x214BC4, *(f32 *)0x214BC8, 55.0f);
}

