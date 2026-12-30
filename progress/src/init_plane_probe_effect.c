typedef struct { f32 x, y, z; } SweepVec3;
/* Collision plane coefficients: normal (x, y, z) and constant d. */
typedef struct { f32 x, y, z, d; } SweepPlane;
/* Collision mesh: its planes table sits at +0x1C. */
typedef struct { u8 pad0[0x1C]; SweepPlane *planes; } SweepMesh;
/* Triangle of the current sweep hit; +8 is its plane index in the mesh. */
typedef struct { u8 pad0[8]; u16 planeIndex; } SweepTri;
/* State of the last trace_sweep: hit flag at +0x78, hit point at +0x80, and
 * the mesh/triangle that was hit at +0x8C/+0x90. */
typedef struct {
    u8 pad0[0x78];
    s32 hit;
    u8 pad7C[4];
    SweepVec3 hitPos;
    SweepMesh *mesh;
    SweepTri *tri;
} SweepState;
/* Plane-probe effect object (shared effect layout): the collision plane it
 * flies against at +0xC, its sound node at +0x1C, position/velocity at
 * +0x54/+0x6C, and the plane offset at +0x84 used by update_plane_burst_effect. */
typedef struct {
    u8 pad0[0xC];
    SweepPlane *plane;
    u8 pad10[0xC];
    s32 sound;
    f32 field20;
    u8 pad24[0x10];
    f32 field34;
    u8 pad38[8];
    s32 field40;
    u8 pad44[0x10];
    SweepVec3 pos;
    SweepVec3 hitPos;
    SweepVec3 vel;
    u8 pad78[0xC];
    f32 planeDist;
} PlaneProbeEffect;
extern SweepState gSweepState;
extern SweepVec3 gLevelOrigin;
extern s32 gTraceMode;
extern s16 D_216C2C;
void init_effect_lifetime(void *);
void trace_sweep(SweepVec3 *, SweepVec3 *, f32);
s32 play_sound_at(void *, s32, s16);

/**
 * Initialises a plane-probe effect and finds the collision plane ahead of it.
 * Sets its lifetime from its definition entry (init_effect_lifetime), the
 * fields at +0x20/+0x34 from constants and +0x40 to 7, then sweep-traces a
 * radius-16 segment from the effect's position along its velocity (gTraceMode
 * 1). On a hit it stores the hit mesh plane, the hit position, and the
 * plane's offset from the level origin; otherwise the plane is cleared.
 * Finally it plays the effect's sound at its position and stores the node.
 */
void init_plane_probe_effect(PlaneProbeEffect *effect) {
    SweepVec3 step;
    SweepVec3 from;
    SweepVec3 to;
    SweepPlane *hitPlane;

    init_effect_lifetime(effect);
    effect->field20 = *(f32 *)0x2165F4;
    effect->field34 = *(f32 *)0x2165F8;
    effect->field40 = 7;
    step = effect->vel;
    step.x *= *(f32 *)0x2165FC;
    step.y *= *(f32 *)0x2165FC;
    step.z *= *(f32 *)0x2165FC;
    to = effect->pos;
    from = to;
    gTraceMode = 1;
    to.x += step.x;
    to.y += step.y;
    to.z += step.z;
    trace_sweep(&from, &to, 16.0f);
    if (gSweepState.hit == 1) {
        hitPlane = &gSweepState.mesh->planes[gSweepState.tri->planeIndex];
        effect->plane = hitPlane;
        effect->planeDist = -(hitPlane->x * gLevelOrigin.x - hitPlane->d + hitPlane->y * gLevelOrigin.y + hitPlane->z * gLevelOrigin.z);
        effect->hitPos.x = gSweepState.hitPos.x;
        effect->hitPos.y = gSweepState.hitPos.y;
        effect->hitPos.z = gSweepState.hitPos.z;
    } else {
        effect->plane = NULL;
    }
    effect->sound = play_sound_at(&effect->pos, 0x7F, D_216C2C);
}
