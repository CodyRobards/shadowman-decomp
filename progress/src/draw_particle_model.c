typedef struct { s32 x, y, z; } ParticlePosWords;
typedef struct {
    u8 pad_00[0x18];
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    ParticlePosWords pos;
    f32 scale;
    f32 mtx[12];
    s32 model;
    s32 unused68;
    s32 unused6C;
    u8 alpha;
    u8 pad_71[0xF];
    s32 object;
    u8 pad_84[0xC];
} ParticleDrawFrame;
typedef struct {
    ParticlePosWords pos;
    f32 alphaFloat;
    u8 pad_10[0x14];
    f32 rotation;
    u8 pad_28[0x24];
    f32 scale;
    u8 pad_50[4];
    f32 life;
    s32 frame;
    u8 pad_5C[0x10];
    s32 texture;
    u8 pad_70[2];
    u8 flags;
} EffectParticleObj;
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 object;
    s32 unk_C;
} ModelTableEntry;
typedef struct {
    s32 pad_0;
    f32 delta;
} EffectClockShort;
void build_euler_rotation_matrix(f32 *, f32 *);
void set_model_color(u8, u8, u8, u8);
void draw_object(ParticleDrawFrame *, s32, s32, s32);
s32 acquire_object(s32);
s32 get_model(s32, s32);
extern ModelTableEntry gModelTable[];
extern EffectClockShort gEffectFrameTimes;

/**
 * Draws one effect particle as a 3D model (called through a table/pointer, so
 * it has no direct callers). The particle's life first counts down by the
 * frame delta and clamps at zero. If the model object for its texture can be
 * acquired, a draw frame is built at its position with its scale, the rotation
 * matrix from its rotation angle, and its model/frame; the float at +0x0C is
 * truncated to a byte (via the usual float-to-u32 conversion sequence against
 * the 2^31 limits in ROM). Without flag bit 1 that byte is the frame alpha and
 * the model is drawn plainly (draw_object modes 2/6); with bit 1 the model is
 * tinted that grey value instead (set_model_color, draw_object modes 6/0x46,
 * which makes draw_object apply the model colour).
 */
void draw_particle_model(EffectParticleObj *particle)
{
    ParticleDrawFrame frame;
    f32 alphaFloat1;
    f32 alphaFloat2;
    f32 alphaFloat3;
    f32 limit1;
    f32 limit2;
    f32 limit3;

    particle->life -= gEffectFrameTimes.delta;
    if (particle->life <= 0.0f) {
        particle->life = 0.0f;
    }
    frame.object = acquire_object(gModelTable[particle->texture].object);
    if (frame.object != 0) {
        frame.pos = particle->pos;
        frame.rotationX = frame.rotationY = frame.rotationZ = 0.0f;
        frame.scale = particle->scale;
        frame.alpha = 0xFF;
        frame.model = get_model(particle->texture, particle->frame);
        frame.unused68 = frame.unused6C = 0;
        {
            u32 first;
            alphaFloat1 = particle->alphaFloat;
            limit1 = *(f32 *)0x215FB0;
            if (!(limit1 <= alphaFloat1)) {
                first = (s32)alphaFloat1;
            } else {
                first = (s32)(alphaFloat1 - limit1) | 0x80000000;
            }
            frame.alpha = first;
        }
        build_euler_rotation_matrix(&particle->rotation, frame.mtx);
        if (!(particle->flags & 2)) {
            u32 alpha;
            alphaFloat2 = particle->alphaFloat;
            limit2 = *(f32 *)0x215FB4;
            {
                u32 t;
                if (!(limit2 <= alphaFloat2)) {
                    t = (s32)alphaFloat2;
                } else {
                    t = (s32)(alphaFloat2 - limit2) | 0x80000000;
                }
                alpha = t;
            }
            frame.alpha = ((u8 *)&alpha)[3];
            draw_object(&frame, 2, 6, 0);
        } else {
            u32 color;
            alphaFloat3 = particle->alphaFloat;
            limit3 = *(f32 *)0x215FB8;
            {
                u32 t;
                if (!(limit3 <= alphaFloat3)) {
                    t = (s32)alphaFloat3;
                } else {
                    t = (s32)(alphaFloat3 - limit3);
                    t |= 0x80000000;
                }
                color = t;
            }
            set_model_color(((u8 *)&color)[3], ((u8 *)&color)[3], ((u8 *)&color)[3], ((u8 *)&color)[3]);
            draw_object(&frame, 6, 0x46, 0);
        }
    }
}
