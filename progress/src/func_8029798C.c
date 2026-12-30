typedef struct {
    f32 x, y, z;
    u8 padC[0x18 - 0xC];
    f32 vx, vy, vz;
    u8 pad24[0x34 - 0x24];
    f32 floor;
    u8 pad38[0x4C - 0x38];
    f32 size;
    f32 unk50;
    f32 unk54;
    u8 pad58[4];
    f32 unk5C;
} Obj8029798C;
typedef struct { u8 pad[0x14]; f32 dt; } Time8029798C;
typedef struct { u8 r, g, b; } Rgb8029798C;
extern Time8029798C gEffectState;
extern Rgb8029798C gSpriteParticleColor;
extern s32 gLoadedObject;
void spawnSprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 acquireObject(s32);
void func_80297748(void *, f32);
void spawn_droplet_particle(void *);

void func_8029798C(Obj8029798C *obj) {
    f32 max;
    f32 s;

    obj->x += obj->vx * gEffectState.dt;
    obj->y += obj->vy * gEffectState.dt;
    obj->z += obj->vz * gEffectState.dt;
    obj->size += gEffectState.dt * *(f32 *)0x215924;
    obj->vy += gEffectState.dt * *(f32 *)0x215928;
    max = *(f32 *)0x21592C;
    if (obj->size > max) {
        obj->size = max;
    }
    func_80297748(obj, obj->unk5C);
    if (obj->y > obj->floor) {
        f32 zero = 0.0f;
        obj->unk50 = zero;
        obj->unk54 = zero;
        spawn_droplet_particle(obj);
    }
    gLoadedObject = acquireObject(0x1B);
    if (gLoadedObject != 0) {
        s = *(f32 *)0x215930;
        spawnSprite(obj->x, obj->y, obj->z, s, s, obj->size, gSpriteParticleColor.r, gSpriteParticleColor.g, gSpriteParticleColor.b, 0xFF, gLoadedObject);
    }
}

