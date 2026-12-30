typedef struct {
    f32 x, y, z;
    f32 unk0C;
    u8 pad10[8];
    f32 vx, vy, vz;
    u8 pad24[0x28];
    f32 size;
    f32 maxLife;
    f32 life;
    f32 frame;
    s32 unk5C;
    u8 pad60[0xC];
    s32 type;
    u8 pad70[2];
    u8 flags;
} P_BA98;
typedef struct { u8 pad0[0x14]; f32 dt; } T_BA98;
typedef struct { u8 b[0x10]; } E_BA98;
extern T_BA98 gEffectState;
extern u8 gEffectColor[];
extern E_BA98 *gLoadedObject;
s32 func_80296698(s32);
E_BA98 *acquireObject(s32);
void apply_drag(void *, s32);
void spawnSprite(f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, void *);

void func_8029BA98(P_BA98 *p) {
    s32 frame;

    p->x += p->vx * gEffectState.dt;
    p->y += p->vy * gEffectState.dt;
    p->z += p->vz * gEffectState.dt;
    apply_drag(p, p->unk5C);
    if (!(p->flags & 1)) {
        p->vy -= gEffectState.dt * *(f32 *)0x215BB8;
    }
    p->size = p->life / p->maxLife * p->unk0C;
    p->life -= gEffectState.dt;
    if (p->life <= 0.0f) {
        p->life = 0.0f;
    }
    gLoadedObject = acquireObject(p->type);
    if (gLoadedObject != NULL) {
        (void)&frame;
        frame = p->frame;
        if (frame >= func_80296698(p->type)) {
            p->life = 0.0f;
            return;
        }
        if (gLoadedObject != NULL) {
            spawnSprite(p->x, p->y, p->z, p->size, p->size, *(f32 *)0x215BBC,
                          gEffectColor[0], gEffectColor[1], gEffectColor[2], gEffectColor[3],
                          &gLoadedObject[frame]);
        }
    }
}

