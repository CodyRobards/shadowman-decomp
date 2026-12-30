typedef struct {
    f32 x, y, z;
    f32 unkC;
    u8 pad10[8];
    f32 vx, vy, vz;
    u8 pad24[0x28];
    f32 size;
    f32 unk50;
    f32 unk54;
    f32 frame;
    s32 unk5C;
    u8 pad60[0xC];
    s32 type;
} Obj8029B880;
typedef struct { u8 pad[0x14]; f32 dt; } Time8029B880;
typedef struct { u8 r, g, b, a; } Rgba8029B880;
extern Time8029B880 gEffectState;
extern Rgba8029B880 gEffectColor;
extern s32 gLoadedObject;
void spawnSprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 get_particle_frame_count(s32);
s32 acquireObject(s32);
void apply_drag(void *, s32);

void func_8029B880(Obj8029B880 *obj) {
    f32 zero;
    s32 frame;

    obj->x += obj->vx * gEffectState.dt;
    obj->y += obj->vy * gEffectState.dt;
    obj->z += obj->vz * gEffectState.dt;
    apply_drag(obj, obj->unk5C);
    obj->size = obj->unk54 / obj->unk50 * obj->unkC;
    obj->unk54 -= gEffectState.dt;
    (void)&zero;
    zero = 0.0f;
    if (obj->unk54 <= zero) {
        obj->unk54 = zero;
    }
    gLoadedObject = acquireObject(obj->type);
    if (gLoadedObject != 0) {
        s32 n;
        s32 i;
        (void)&frame;
        frame = obj->frame;
        n = get_particle_frame_count(obj->type);
        i = frame;
        i = i < n;
        if (!i) {
            obj->unk54 = zero;
            return;
        }
        if (gLoadedObject != 0) {
            spawnSprite(obj->x, obj->y, obj->z, obj->size, obj->size, *(f32 *)0x215BAC, gEffectColor.r, gEffectColor.g, gEffectColor.b, gEffectColor.a, gLoadedObject + frame * 0x10);
        }
    }
}

