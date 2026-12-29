typedef struct {
    f32 x, y, z;
} SpiritVec;

typedef struct {
    u8 pad[0x2C];
    s8 *effect;
} SpiritAttachment;

typedef struct {
    SpiritVec pos;
    f32 frame;
    u8 pad10[0x14];
    SpiritVec angles;
    u8 pad30[0x14];
    SpiritAttachment *attachment;
    u8 pad48[4];
    f32 scale, duration, remaining;
    u8 pad58[0x1B];
    s8 active;
} SpiritObject;

typedef struct {
    u8 pad[0x24];
    SpiritVec pos;
} SpiritPlayer;

typedef struct {
    u8 pad[0x14];
    f32 dt;
    u8 pad18[8];
    u8 disabled;
} SpiritTime;

typedef struct {
    u8 pad[0x18];
    SpiritVec angles, pos;
    f32 scale;
    u8 pad34[0x30];
    s32 anim;
    s32 extra0, extra1;
    u8 alpha;
    u8 pad71[0xF];
    u8 *display;
    u8 pad84[0xC];
} SpiritDraw;

typedef struct {
    u8 r, g, b, a;
} SpiritColor;

typedef struct {
    u32 words[0x781];
} SpiritMesh;

typedef struct {
    u32 pad[2];
    SpiritMesh source;
    SpiritMesh copy;
} SpiritMeshes;

extern SpiritPlayer gCamera;
extern SpiritTime gEffectState;
extern SpiritColor gEffectColors[4];
extern SpiritMeshes *gTrailSet;
extern u16 gCameraMotionMode[];
extern u8 *loadedObject;
extern s32 D_8002C704;

void stop_sound(s8 *);
void spawnSprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, u8 *);
void set_model_color(u8, u8, u8, u8);
void func_8025DD7C(void *, s32, s32, s32);
u8 func_80260888(void *);
u8 *acquireObject(s32);
s32 get_model(s32, s32);
s32 func_80296A04(s32);
void func_8029DB24(void *);
void func_802A6548(void *, s32);

void update_spirit(SpiritObject *obj) {
    SpiritVec delta;
    SpiritDraw draw;
    SpiritAttachment *attachment = obj->attachment;
    s32 mode;
    u8 alpha;

    delta.x = obj->pos.x - gCamera.pos.x;
    delta.y = obj->pos.y - gCamera.pos.y;
    delta.z = obj->pos.z - gCamera.pos.z;
    if (obj->active == 0) {
        obj->angles.y += gEffectState.dt * 2.5f;
        if (!(gCameraMotionMode[0] & 4) &&
            delta.x * delta.x + delta.y * delta.y + delta.z * delta.z < 6400.0f) {
            if (attachment != NULL && attachment->effect != NULL) {
                stop_sound(attachment->effect);
            }
            if (func_80260888(obj) == 1) {
                func_802A6548(obj, 0x30);
            } else {
                func_802A6548(obj, 0x2F);
            }
            obj->active = 1;
            obj->remaining = obj->duration = 200.0f;
            gTrailSet->copy = gTrailSet->source;
        }
    } else {
        obj->pos.x -= delta.x * 0.25f;
        obj->pos.y -= delta.y * 0.25f;
        obj->pos.z -= delta.z * 0.25f;
        obj->angles.y += gEffectState.dt * 8.5f;
        obj->remaining -= gEffectState.dt;
        if (obj->remaining <= 0.0f) {
            obj->remaining = 0.0f;
        }
    }
    obj->frame += gEffectState.dt;
    if (func_80296A04(0xC) < (s32)obj->frame) {
        obj->frame = 0.0f;
    }
    if (gEffectState.disabled != 0 && obj->active == 0) {
        return;
    }
    func_8029DB24(obj);
    if (obj->active != 0) {
        mode = 6;
        alpha = (u32)(obj->remaining / obj->duration * 255.0f);
    } else {
        mode = 4;
        alpha = 255;
    }
    loadedObject = acquireObject(0x16);
    if (loadedObject != NULL) {
        gEffectColors[0].a = gEffectColors[1].a = gEffectColors[2].a = gEffectColors[3].a = (u32)(obj->remaining / obj->duration * 255.0f);
        if (loadedObject != NULL) {
            spawnSprite(obj->pos.x, obj->pos.y, obj->pos.z, obj->scale, obj->scale, 1.0f,
                          gEffectColors[0].r, gEffectColors[0].g, gEffectColors[0].b, gEffectColors[0].a, loadedObject);
        }
    }
    draw.display = acquireObject(D_8002C704);
    if (draw.display != NULL) {
        draw.pos = obj->pos;
        draw.angles = obj->angles;
        draw.anim = get_model(0xC, 0);
        draw.extra0 = draw.extra1 = 0;
        draw.scale = obj->scale * 0.005882353f;
        draw.alpha = 255;
        set_model_color(alpha, 0xFF, 0xFF, 0xFF);
        func_8025DD7C(&draw, 4, mode, 0);
    }
}
