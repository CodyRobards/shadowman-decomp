s32 spawn_effect_from_body(f32, f32, float);

/**
 * Table-dispatched wrapper (second of the four consecutive wrappers before
 * spawn_effect_from_body): spawns the body effect with the body-local X and
 * drop-Y float constants stored at 0x214BB4/0x214BB8 (in a data segment not
 * loaded in this project, so their values are not visible here) and a
 * body-local Z offset of 65.0f.
 */
void spawn_body_effect_variant_2(void) {
    spawn_effect_from_body(*(f32 *)0x214BB4, *(f32 *)0x214BB8, 65.0f);
}
