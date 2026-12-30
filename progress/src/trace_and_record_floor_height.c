typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x38]; f32 f38; u8 pad2[0x6C-0x3C]; } Ent;
extern Ent gWeaponInfo[];
extern u8 *gBody;
extern u8 *gActor;
extern struct { u8 p[0x78]; s32 f78; f32 f7C; f32 f80; f32 f84; u8 p2[4]; u8 *f8C; u8 *f90; } gSweepState;
s32 trace_collision(Vec3 *, Vec3 *, f32);

/**
 * Traces collision straight down from the body position (raised by the actor type's f38 height add)
 * toward body Y minus a ROM constant, with radius 5.0f. On a sweep hit it records the struck surface
 * (hit mesh base plus triangle index * 16), the hit height and the triangle kind on the actor; on a
 * miss it changes nothing and the body position is never written.
 */
void trace_and_record_floor_height(void) {
    Vec3 traceStart;
    Vec3 traceEnd;
    Vec3 *p = (Vec3 *)gBody;
    traceStart = *p;
    traceStart.y += gWeaponInfo[gActor[0x40]].f38;
    traceEnd.x = traceStart.x;
    traceEnd.y = *(f32 *)(gBody + 0x28) - *(f32 *)0x214290;
    traceEnd.z = traceStart.z;
    trace_collision(&traceStart, &traceEnd, 5.0f);
    if (gSweepState.f78 != 0) {
        *(s32 *)(gActor + 0xDC) = *(s32 *)(gSweepState.f8C + 0x1C) + *(u16 *)(gSweepState.f90 + 8) * 0x10;
        *(f32 *)(gActor + 0xD8) = gSweepState.f84;
        *(s16 *)(gActor + 0xE0) = gSweepState.f90[2];
    }
}

