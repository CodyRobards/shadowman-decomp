typedef struct {
    f32 x, y, z;
} Vec3f8028;

typedef struct {
    u8 pad00[0x24];
    Vec3f8028 bodyPos;
} Body8028C0E8;

typedef struct {
    u8 pad00[0x40];
    u8 weaponIndex;
    u8 pad41[0x6F];
    f32 bodyHeight;
} Actor8028C0E8;

typedef struct {
    u8 pad00[0x30];
    f32 heightOffset;
    u8 pad34[0x38];
} WeaponInfo8028C0E8;

typedef struct {
    u8 pad00[0x78];
    s32 hitFlag;
    u8 pad7C[8];
    f32 hitHeight;
} SweepState8028C0E8;

void run_trace_sweep_with_mode(Vec3f8028 *, Vec3f8028 *, f32, s32);
void draw_sweep_debug_segment(Vec3f8028, Vec3f8028, s32, s32, s32);

extern Body8028C0E8 *gBody;
extern SweepState8028C0E8 gSweepState;
extern Actor8028C0E8 *gActor;
extern WeaponInfo8028C0E8 gWeaponInfo[];

/**
 * Sweep vertically from just above the body position and store the result
 * in the actor's bodyHeight (+0xB0), which the caller then uses as the
 * body's new Y. The sweep starts at bodyPos.y + *(f32 *)0x215338 and runs
 * to start.y + *(f32 *)0x21533C (mode 1, radius 10.0f); the empty stub
 * draw_sweep_debug_segment is called with the segment in between. On a sweep hit
 * (hitFlag == 1) with positive hitHeight, bodyHeight is the hit height
 * minus the current weapon's heightOffset; otherwise it takes the
 * default constant at 0x215340.
 */
void update_actor_body_height_from_sweep(void) {
    Vec3f8028 end;
    Vec3f8028 start;

    start.x = gBody->bodyPos.x;
    start.y = gBody->bodyPos.y + *(f32 *)0x215338;
    start.z = gBody->bodyPos.z;
    end.x = start.x;
    end.y = start.y + *(f32 *)0x21533C;
    end.z = start.z;
    run_trace_sweep_with_mode(&start, &end, 10.0f, 1);
    draw_sweep_debug_segment(start, end, 0xFF, 0, 0xFF);
    if (gSweepState.hitFlag == 1 && gSweepState.hitHeight > 0.0f) {
        gActor->bodyHeight = gSweepState.hitHeight - gWeaponInfo[gActor->weaponIndex].heightOffset;
    } else {
        gActor->bodyHeight = *(f32 *)0x215340;
    }
}
