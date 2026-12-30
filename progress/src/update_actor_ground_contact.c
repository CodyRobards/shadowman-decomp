typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x30]; f32 originAboveFloor; f32 f34; f32 probeStartHeight; u8 pad2[0x6C - 0x3C]; } Ent;
extern Ent gWeaponInfo[];
extern u8 *gBody;
extern u8 *gActor;
extern struct { u8 p[0x78]; s32 hit; f32 f7C; f32 f80; f32 floorY; u8 p2[4]; u8 *mesh; u8 *tri; } gSweepState;
s32 trace_collision(Vec3 *, Vec3 *, f32);
s32 func_8010B74C(void);

/**
 * Probes the floor below the actor and lands it if it has fallen onto it.
 * Traces collision (radius 1) from the body position raised by the actor
 * type's probeStartHeight down past the body origin, first advancing the
 * body's fall step at +0x10. On a sweep hit it copies the hit floor height
 * to the actor (+0xD8), the surface id (mesh base at sweep mesh+0x1C plus
 * triangle index at tri+8 times 0x10) to +0xDC, the triangle kind byte
 * (tri+2) to +0xE0, and sets actor flag bit 0x40000 at +0x44. If the body
 * origin plus its fall step, minus the type's originAboveFloor, is below
 * that floor height, it zeroes the fall step, snaps the body Y to
 * floorY + originAboveFloor and returns 1; otherwise returns 0.
 */
s32 update_actor_ground_contact(void) {
    Vec3 start, end;
    f32 originAboveFloor, floorY;

    start = *(Vec3 *)(gBody + 0x24);
    start.y += gWeaponInfo[gActor[0x40]].probeStartHeight;
    end.x = start.x;
    end.y = *(f32 *)(gBody + 0x28) - *(f32 *)0x101F58;
    end.z = start.z;
    *(f32 *)(gBody + 0x10) -= *(f32 *)0x101F5C;
    trace_collision(&start, &end, 1.0f);
    if (gSweepState.hit) {
        *(s32 *)(gActor + 0xDC) = *(s32 *)(gSweepState.mesh + 0x1C) + *(u16 *)(gSweepState.tri + 8) * 0x10;
        *(f32 *)(gActor + 0xD8) = gSweepState.floorY;
        *(s16 *)(gActor + 0xE0) = gSweepState.tri[2];
        *(s32 *)(gActor + 0x44) |= 0x40000;
    }
    originAboveFloor = gWeaponInfo[gActor[0x40]].originAboveFloor;
    floorY = gSweepState.floorY;
    if ((*(f32 *)(gBody + 0x28) + *(f32 *)(gBody + 0x10) - originAboveFloor) < floorY) {
        *(f32 *)(gBody + 0x10) = 0.0f;
        *(f32 *)(gBody + 0x28) = floorY + originAboveFloor;
        return 1;
    }
    return 0;
}
