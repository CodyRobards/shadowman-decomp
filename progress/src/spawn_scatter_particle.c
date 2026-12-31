f32 random_offset(f32);
f32 random_scaled(f32);
void angles_to_matrix(f32 *, f32 *);
extern s32 D_80036D98;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    u8 pad10[0x8];
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 pad24[0x28];
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    u8 pad60[0xC];
    s32 f6C;
    u16 f70;
    s8 f72;
} Rec;

Rec *spawn_particle(void *, s32, s32 *);

/**
 * Spawns one scatter particle at position (jittered by up to 1.2 units): the direction vector is
 * rotated by random angles, scaled by 0.8-1.0, and stored as its velocity. Sets the particle kind to
 * 7, default lifetime/size fields, directionScale at +0x5C, particleSize in both size fields, and
 * kindFlag at +0x72. Returns the particle, or NULL if spawn_particle failed.
 */
Rec *spawn_scatter_particle(f32 *position, f32 *direction, f32 directionScale, f32 particleSize, s32 kindFlag) {
    f32 in[3];
    f32 out[3];
    f32 m[11];
    Rec *r;
    f32 x, y, z;
    f32 scale;

    r = spawn_particle(position, 0, &D_80036D98);
    if (r != 0) {
        r->f6C = 7; r->f50 = r->f54 = 15.0f; r->f58 = 2.0f; r->fC = r->f4C = 48.0f;
        r->f0 += random_offset(1.2f);
        r->f4 += random_offset(1.2f);
        r->f8 += random_offset(1.2f);
        in[0] = random_offset(40.0f);
        in[1] = random_offset(40.0f);
        in[2] = 0;
        angles_to_matrix(in, m);
        x = direction[0];
        y = direction[1];
        z = direction[2];
        out[0] = x * m[0] + y * m[1] + z * m[2];
        out[1] = x * m[3] + y * m[4] + z * m[5];
        out[2] = x * m[6] + y * m[7] + z * m[8];
        scale = random_scaled(0.2f) + 0.8f;
        r->f18 = out[0] * scale;
        r->f1C = out[1] * scale;
        r->f20 = out[2] * scale;
        r->f5C = directionScale;
        r->f50 = r->f54 = particleSize;
        r->f72 = kindFlag;
        r->fC = r->f4C;
    }
    return r;
}
