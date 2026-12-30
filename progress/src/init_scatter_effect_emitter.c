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
/* Plane-probe effect object (shared effect layout, as in
 * init_plane_probe_effect): the collision plane at +0xC that the scatter
 * emitter bursts against, position/velocity at +0x54/+0x6C. */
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
extern s32 gTraceMode;
void init_effect_lifetime(void *);
void trace_sweep(SweepVec3 *, SweepVec3 *, f32);

/**
 * Initialises a scatter-effect emitter (updated by
 * update_scatter_effect_emitter). Sets its lifetime from its definition
 * entry (init_effect_lifetime), the fields at +0x20/+0x34 from constants
 * and +0x40 to 7, then sweep-traces a radius-16 segment from the emitter's
 * position along its scaled velocity (gTraceMode 1). On a hit it stores
 * the hit mesh plane at +0xC -- the plane the update bursts against when
 * the emitter crosses it -- otherwise that plane is cleared.
 */
void init_scatter_effect_emitter(PlaneProbeEffect *effect) {
    SweepVec3 step;
    SweepVec3 from;
    SweepVec3 to;
    SweepState *sweepState;
    f32 field20Value;
    f32 field34Value;

    init_effect_lifetime(effect);
    field20Value = *(f32 *)0x216658;
    field34Value = *(f32 *)0x21665C;
    effect->field40 = 7;
    effect->field20 = field20Value;
    effect->field34 = field34Value;
    step = effect->vel;
    step.x *= *(f32 *)0x216660;
    step.y *= *(f32 *)0x216660;
    step.z *= *(f32 *)0x216660;
    to = effect->pos;
    from = to;
    gTraceMode = 1;
    to.x += step.x;
    to.y += step.y;
    to.z += step.z;
    trace_sweep(&from, &to, 16.0f);
    sweepState = &gSweepState;
    if (sweepState->hit == 1) {
        effect->plane = &sweepState->mesh->planes[sweepState->tri->planeIndex];
    } else {
        effect->plane = NULL;
    }
}
