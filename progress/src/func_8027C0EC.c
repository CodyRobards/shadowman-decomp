typedef struct {
    u8 pad[0x24];
    f32 x, y, z;
} Obj8027C0EC;

u32 randomNext(void);
f32 clamp_f32_symmetric(f32);
void spawn_effect_at(f32 *, f32 *, void *, s32, s32, s32);
extern u8 D_2178AC[];
extern Obj8027C0EC *gBody;
extern Obj8027C0EC gCamera;
extern u8 *gActor;

static inline s32 rand8027C0EC(u16 min, s32 max) {
    s32 r = randomNext();
    return r % (max - min + 1) + min;
}

void func_8027C0EC(void) {
    f32 dir[3];
    f32 pos[3];
    f32 height = *(f32 *)0x214620;
    f32 a;
    f32 b;

    pos[0] = gBody->x;
    pos[1] = gBody->y + height;
    pos[2] = gBody->z;
    a = rand8027C0EC(1, 30);
    b = rand8027C0EC(1, 30);
    a -= *(f32 *)0x214624;
    b -= *(f32 *)0x214624;
    dir[0] = gCamera.x - gBody->x + a;
    dir[1] = gCamera.y - gBody->y - height + b;
    dir[2] = gCamera.z - gBody->z - a;
    dir[1] = clamp_f32_symmetric(dir[1]);
    spawn_effect_at(pos, dir, D_2178AC, 0, 1, gActor[0x40]);
}

