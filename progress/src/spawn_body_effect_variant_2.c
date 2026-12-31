s32 spawn_effect_from_body(f32, f32, float);

/**
 * Table-dispatched wrapper (second of four consecutive wrappers before spawn_effect_from_body): spawns
 * the body effect with the float constants at 0x214BB4/0x214BB8 (unloaded data segment) and local Z
 * offset 65.0f.
 */
void spawn_body_effect_variant_2(void) {
    spawn_effect_from_body(*(f32 *)0x214BB4, *(f32 *)0x214BB8, 65.0f);
}
