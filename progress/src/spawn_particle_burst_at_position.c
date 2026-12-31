f32 random_offset(f32);
f32 random_scaled(f32);
void *spawn_particle(f32 *, f32 *, void *);
extern u32 D_80036D78;

typedef struct { unsigned char pad_0[76]; f32 field_4C; f32 field_50; f32 field_54; f32 field_58; } __repair_record_temp_v0;
typedef struct { s32 w[3]; } vec3w;

/**
 * Spawns 32 particles (template D_80036D78) around a world position: each gets a position jittered
 * per-axis around the center and a random velocity with an upward bias, then its scale,
 * lifetime/duration and frame are set from random ranges. Always returns 0.
 */
s32 spawn_particle_burst_at_position(void *centerPos) {
    f32 velocity[3];
    vec3w position;
    f32 velJitter;
    f32 posJitter;
    f32 lifetime;
    u32 spawned;
    __repair_record_temp_v0 *rec;

    velJitter = *(f32 *)0x215C18;
    posJitter = *(f32 *)0x215C1C;
    spawned = 0;
    do {
        velocity[0] = random_offset(velJitter);
        velocity[1] = random_offset(*(f32 *)0x215C20) + velJitter;
        velocity[2] = random_offset(velJitter);
        position = *(vec3w *)centerPos;
        ((f32 *)position.w)[0] += random_offset(posJitter);
        ((f32 *)position.w)[1] += random_offset(posJitter);
        ((f32 *)position.w)[2] += random_offset(posJitter);
        rec = spawn_particle((f32 *)position.w, velocity, &D_80036D78);
        if (rec != NULL) {
            rec->field_4C = random_scaled(velJitter) + *(f32 *)0x215C24;
            lifetime = random_scaled(*(f32 *)0x215C28) + *(f32 *)0x215C2C;
            rec->field_58 = *(f32 *)0x215C30;
            rec->field_54 = lifetime;
            rec->field_50 = lifetime;
        }
        spawned++;
    } while (spawned < 0x20U);
    return 0;
}

