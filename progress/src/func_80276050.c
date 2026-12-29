typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x38]; f32 f38; u8 pad2[0x6C-0x3C]; } Ent;
extern Ent gWeaponInfo[];
extern u8 *gBody;
extern u8 *gActor;
extern struct { u8 p[0x78]; s32 f78; f32 f7C; f32 f80; f32 f84; u8 p2[4]; u8 *f8C; u8 *f90; } gSweepState;
s32 trace_collision(Vec3 *, Vec3 *, f32);

void func_80276050(void) {
    Vec3 a;
    Vec3 b;
    Vec3 *p = (Vec3 *)gBody;
    a = *p;
    a.y += gWeaponInfo[gActor[0x40]].f38;
    b.x = a.x;
    b.y = *(f32 *)(gBody + 0x28) - *(f32 *)0x214290;
    b.z = a.z;
    trace_collision(&a, &b, 5.0f);
    if (gSweepState.f78 != 0) {
        *(s32 *)(gActor + 0xDC) = *(s32 *)(gSweepState.f8C + 0x1C) + *(u16 *)(gSweepState.f90 + 8) * 0x10;
        *(f32 *)(gActor + 0xD8) = gSweepState.f84;
        *(s16 *)(gActor + 0xE0) = gSweepState.f90[2];
    }
}

