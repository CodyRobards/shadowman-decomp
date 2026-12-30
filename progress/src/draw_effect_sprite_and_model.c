typedef struct { f32 x, y, z; } Vec3_802AD8A4;
typedef struct {
    u8 pad0[0x18];
    Vec3_802AD8A4 rot;
    Vec3_802AD8A4 pos;
    f32 scale;
    f32 mtx[3][3];
    u8 pad58[0xC];
    s32 tex;
    s32 unk68;
    s32 unk6C;
    u8 unk70;
    u8 pad71[0xF];
    s32 ent;
    u8 pad84[0xC];
} Draw_802AD8A4;
typedef struct {
    u8 pad0[0x2C];
    f32 duration;
    f32 timer;
    u8 pad34[0x1D];
    s8 state;
    u8 pad52[2];
    Vec3_802AD8A4 pos;
    u8 pad60[0x24];
    Vec3_802AD8A4 rot;
} Obj_802AD8A4;
void spawnSprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
void build_euler_matrix(void *, void *);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);
s32 acquireObject(s32);
s32 get_model(s32, f32);
extern s32 gLoadedObject;
extern s32 gEffectModelObjectId;
extern u8 gEffectColor[];

void draw_effect_sprite_and_model(Obj_802AD8A4 *arg0) {
    Draw_802AD8A4 draw;
    s32 ent;
    s32 alpha;

    switch (arg0->state) {
        case 0:
            ent = acquireObject(0x26);
            gLoadedObject = ent;
            if (ent != 0) {
                spawnSprite(arg0->pos.x, arg0->pos.y, arg0->pos.z, 48.0f, *(f32 *)0x216694, *(f32 *)0x216698, gEffectColor[0], gEffectColor[1], gEffectColor[2], gEffectColor[3], ent);
            }
            break;
        case 1:
        case 2:
            draw.ent = acquireObject(gEffectModelObjectId);
            if (draw.ent != 0) {
                alpha = (s32)((arg0->timer / arg0->duration) * *(f32 *)0x21669C);
                if (alpha > 0) {
                    if (alpha >= 0x100) {
                        alpha = 0xFF;
                    }
                    draw.pos = arg0->pos;
                    draw.rot = arg0->rot;
                    draw.tex = get_model(0x11, 0.0f);
                    draw.unk6C = 0;
                    draw.unk68 = 0;
                    draw.unk70 = 0xFF;
                    draw.scale = *(f32 *)0x2166A0 - ((arg0->timer / arg0->duration) * *(f32 *)0x2166A0);
                    build_euler_matrix(&draw.rot, draw.mtx);
                    set_model_color(alpha & 0xFF, alpha & 0xFF, alpha & 0xFF, alpha & 0xFF);
                    draw_object(&draw, 6, 0x46, -1);
                }
            }
            break;
    }
}
