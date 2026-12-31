s32 random_next();
s32 set_mem(void *, s32, s32);
f32 random_offset(f32);
f32 random_scaled(f32);
s32 spawn_effect(s32, s32, void *, f32, f32, s32);
s32 spawn_effect_particle_full(s32, void *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
/**
 * Effect hook (called via a table) taking a position pointer (kept as s32
 * to match the spawn helpers' signatures): builds a zero velocity vector,
 * then makes two independent coin flips (random_next() & 1). On the first it
 * spawns effect texture 0x2D at the position with a randomised scale and
 * drag; on the second it spawns a textured (0x1C) drag particle with
 * randomised size and lifetime, a random starting frame 0-2 and black
 * colour. Both keep flags=1. The float ranges come from the ROM constant
 * pairs at 0x217F0C..0x217F24.
 */
void maybe_spawn_random_effects(s32 position) {
    char zeroVelocity[16];
    f32 effectScale;
    f32 particleSize;
    f32 particleLifetime;
    set_mem(zeroVelocity, 0, 0xC);
    if (!(random_next() & 1)) {
        effectScale = random_scaled(*(f32 *)0x217F0C) + *(f32 *)0x217F10;
        spawn_effect(0x2D, position, zeroVelocity, effectScale, random_scaled(*(f32 *)0x217F14) + *(f32 *)0x217F18, 1);
    }
    if (!(random_next() & 1)) {
        particleSize = random_scaled(*(f32 *)0x217F1C) + *(f32 *)0x217F20;
        particleLifetime = random_offset(*(f32 *)0x217F20) + *(f32 *)0x217F24;
        spawn_effect_particle_full(position, zeroVelocity, 0.95f, particleSize, particleLifetime, 0x1C, (f32)(random_next() % 3), 0, 0, 0, 1);
    }
}
