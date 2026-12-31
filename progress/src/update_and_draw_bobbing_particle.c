typedef struct { f32 x, y, z; } Vec3_8029A354;
typedef struct {
    Vec3_8029A354 pos;
    u8 padC[0x10];
    f32 unk1C;
    u8 pad20[4];
    Vec3_8029A354 vel;
    u8 pad30[0x1C];
    f32 unk4C;
    f32 unk50;
    f32 unk54;
} Obj_8029A354;
typedef struct {
    u8 pad0[0x18];
    Vec3_8029A354 vel;
    Vec3_8029A354 pos;
    f32 unk30;
    u8 pad34[0x30];
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    u8 unk70;
    u8 pad71[0xF];
    s32 unk80;
    u8 pad84[0xC];
} Rec_8029A354;
typedef union { u32 w; u8 b[4]; } Col_8029A354;
typedef struct { u8 pad[0x14]; f32 unk14; } Time_8029A354;
extern Time_8029A354 gEffectState;
f32 random_scaled(f32);
void draw_object(void *, s32, s32, s32);
s32 acquire_object(s32);
s32 get_model(s32, f32);

/**
 * Steps a particle and draws it as a model: its Y bobs by unk1C (which random-walks via random_scaled),
 * vel.y gains gravity, scale unk4C shrinks while positive and life unk54 counts down to zero. If
 * get_model(3, 0) and acquire_object(8) succeed it builds a draw record (pos, vel reused as rotation
 * angles at +0x18, scale at +0x30, model at +0x64, model list at +0x80) with the +0x70 colour byte
 * derived from life/duration, and calls draw_object(record, 0, 6, -1).
 */
void update_and_draw_bobbing_particle(Obj_8029A354 *particle)
{
    Rec_8029A354 rec;
    Col_8029A354 col;
    s32 model;

    particle->pos.y += particle->unk1C;
    particle->unk1C += (random_scaled(*(f32 *)0x215A94) + *(f32 *)0x215A98) * gEffectState.unk14;
    particle->vel.y += gEffectState.unk14 * *(f32 *)0x215A9C;
    if (particle->unk4C > 0.0f) {
        particle->unk4C -= gEffectState.unk14 * *(f32 *)0x215AA0;
    }
    particle->unk54 -= gEffectState.unk14;
    if (particle->unk54 <= 0.0f) {
        particle->unk54 = 0.0f;
    }
    model = get_model(3, 0.0f);
    if (model != 0) {
        rec.unk80 = acquire_object(8);
        if (rec.unk80 != 0) {
            rec.pos = particle->pos;
            rec.unk64 = model;
            rec.vel = particle->vel;
            rec.unk6C = 0;
            rec.unk68 = 0;
            rec.unk30 = particle->unk4C;
            {
                f32 t = particle->unk54 / particle->unk50 * *(f32 *)0x215AA4;
                f32 lim = *(f32 *)0x215AA8;
                s32 v;
                if (!(lim <= t)) {
                    v = (s32)t;
                } else {
                    v = (s32)(t - lim) | 0x80000000;
                }
                col.w = v;
            }
            rec.unk70 = ((u8 *)&col.w)[3];
            draw_object(&rec, 0, 6, -1);
        }
    }
}
