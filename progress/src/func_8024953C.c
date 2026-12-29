typedef struct { u8 pad0[0x12]; u16 radius; } Info;
typedef struct { f32 x, y, z; u8 padC[0x58]; Info *info; } Actor;
extern Actor *gBody;
extern void *memset(void *, int, unsigned int);
f32 randomScaled(f32);
f32 randomOffset(f32);
void *func_80299D50(s32, void *, void *, f32, f32, s32);
void func_8024953C(void) {
    f32 vel[3];
    f32 pos[3];
    s32 i;

    setMem(vel, 0, 0xC);
        func_80299D50(3, gBody, vel, randomScaled(16.0f) + 4.0f, randomScaled(0.125f) + 0.1f, 1);
    for (i = 0; i < 8; i++) {
        pos[0] = gBody->x + randomOffset(gBody->info->radius);
        pos[1] = gBody->y + randomOffset(gBody->info->radius);
        pos[2] = gBody->z + randomOffset(gBody->info->radius);
        func_80299D50(15, pos, vel, randomScaled(4.0f) + 3.0f, randomScaled(0.2f) + 0.2f, 1);
    }
}
