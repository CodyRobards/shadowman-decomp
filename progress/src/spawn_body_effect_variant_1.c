s32 spawn_effect_from_body(f32, f32, f32);
/* Table-dispatched wrapper (no direct callers) spawning the body effect
   at fixed local offsets: localX and dropY load from ROM constants in
   the unloaded data segment at 0x214BAC/0x214BB0, localZ is 65.0f.
   Siblings spawn_body_effect_variant_2.. use the next constant pairs. */
void spawn_body_effect_variant_1(void) {
    spawn_effect_from_body(*(f32 *)0x214BAC, *(f32 *)0x214BB0, 65.0f);
}
