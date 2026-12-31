s32 play_sound_at(); f32 random_scaled(f32); s32 get_particle_frame_count(); void *spawn_particle(); extern char D_80036D38[];
typedef struct { unsigned char p0[12]; float size; unsigned char p10[20]; float rotX,rotY,rotZ; unsigned char p30[20]; int sound; unsigned char p48[4]; float scale,duration,life,frame,drag; unsigned char p60[19]; signed char state;} R;
static const f32 zero_value=0.0f;
/**
 * Spawn a particle from the fixed template at D_80036D38 at the given
 * position (arg0, a 3-float position passed as s32 by the declaring
 * callers), scaled by arg1, and start sound 0x104 at it (the returned
 * handle is stored at particle+0x44). The particle gets the fixed
 * size/life, duration and drag constants in ROM at 0x215DB0, 0x215DB4
 * and 0x215DB8, zero rotation, and a random starting frame within
 * template 0x1D's frame count. Returns the particle, or NULL when the
 * pool is empty. Used by create_effect kinds 0, 12 and 13 (scales 1.0,
 * 0.9 and 2.5) and the object particle spawners.
 */
void *spawn_particle_with_sound(s32 position, f32 scale)
{
    f32 sizeAndLife;
    void *particle;
    particle = spawn_particle(position, 0, D_80036D38);
    if (particle) {
        f32 duration;
        f32 zeroAngle;
        sizeAndLife = *(f32 *)0x215DB0;
        duration = *(f32 *)0x215DB4;
        zeroAngle = 0.0f;
        ((R *)particle)->state = 0;
        ((R *)particle)->scale = scale;
        ((R *)particle)->life = sizeAndLife;
        ((R *)particle)->size = sizeAndLife;
        ((R *)particle)->duration = duration;
        ((R *)particle)->rotZ = zeroAngle;
        ((R *)particle)->rotY = zeroAngle;
        ((R *)particle)->rotX = zeroAngle;
        ((R *)particle)->frame = random_scaled((f32)(get_particle_frame_count(0x1D) - 1));
        ((R *)particle)->sound = play_sound_at(particle, 0xff, 0x104);
        ((R *)particle)->drag = *(f32 *)0x215DB8;
    }
    return particle;
}
