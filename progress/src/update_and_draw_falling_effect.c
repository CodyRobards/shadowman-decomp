typedef struct { f32 x, y, z; } Vec3_8029D2F8;
typedef struct {
    Vec3_8029D2F8 pos;
    u8 padC[0x18];
    Vec3_8029D2F8 vel;
    u8 pad30[0x1C];
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    u8 pad58[0x1B];
    s8 state;
} Obj_8029D2F8;
typedef struct {
    u8 pad0[0x18];
    Vec3_8029D2F8 vel;
    Vec3_8029D2F8 pos;
    f32 unk30;
    u8 pad34[0x30];
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    u8 unk70;
    u8 pad71[0xF];
    s32 unk80;
    u8 pad84[0xC];
} Rec_8029D2F8;
typedef struct { u8 pad[0x14]; f32 unk14; } Time_8029D2F8;
typedef struct { s32 pad; f32 step; } Step_8029D2F8;
typedef struct { u8 pad[0x24]; Vec3_8029D2F8 pos; } Cam_8029D2F8;
extern Time_8029D2F8 gEffectState;
extern Step_8029D2F8 gEffectFrameTimes;
extern Cam_8029D2F8 gCamera;
extern s32 D_8002C6C4;
void play_close_range_effect_sound();
s32 acquire_object(s32);
s32 get_model(s32, f32);
void set_model_color(u8, s32, s32, s32);
void draw_object(void *, s32, s32, s32);

/**
 * Update one falling effect particle and draw it: gravity accelerates it, a sound plays and it enters
 * its fade-out state when it comes near the camera, then it is drawn with an alpha that fades from its
 * remaining lifetime (drawn opaque before that trigger).
 */
void update_and_draw_falling_effect(Obj_8029D2F8 *obj)
{
    Rec_8029D2F8 rec;
    Vec3_8029D2F8 offsetFromCamera;

    if (obj->state == 0) {
        obj->vel.y += gEffectFrameTimes.step * *(f32 *)0x215CB4;
        offsetFromCamera.x = obj->pos.x - gCamera.pos.x;
        offsetFromCamera.y = obj->pos.y - gCamera.pos.y;
        offsetFromCamera.z = obj->pos.z - gCamera.pos.z;
        if (offsetFromCamera.x * offsetFromCamera.x + offsetFromCamera.y * offsetFromCamera.y + offsetFromCamera.z * offsetFromCamera.z < *(f32 *)0x215CB8) {
            play_close_range_effect_sound();
            obj->state++;
        }
    } else {
        obj->vel.y += gEffectState.unk14 * *(f32 *)0x215CBC;
        obj->unk4C += gEffectState.unk14 * *(f32 *)0x215CC0;
        obj->unk54 -= gEffectState.unk14;
        if (obj->unk54 <= 0.0f) {
            obj->unk54 = 0.0f;
        }
    }
    rec.unk80 = acquire_object(D_8002C6C4);
    if (rec.unk80 != 0) {
        u32 alpha;
        s32 mode;

        rec.pos = obj->pos;
        rec.vel = obj->vel;
        rec.unk64 = get_model(8, 0.0f);
        rec.unk6C = 0;
        rec.unk68 = 0;
        rec.unk30 = obj->unk4C;
        rec.unk70 = 0xFF;
        if (obj->state != 0) {
            f32 fadeAlpha = obj->unk54 / obj->unk50 * *(f32 *)0x215CC4;
            f32 alphaLimit = *(f32 *)0x215CC8;
            mode = 6;
            if (!(alphaLimit <= fadeAlpha)) {
                alpha = (s32)fadeAlpha;
            } else {
                alpha = (s32)(fadeAlpha - alphaLimit) | 0x80000000;
            }
        } else {
            alpha = 0xFF;
            mode = 4;
        }
        set_model_color(alpha, 0xFF, 0xFF, 0xFF);
        draw_object(&rec, 4, mode, 0);
    }
}

