/* Bounding sphere of a sweepable model (s16 centre, u16 radius). */
typedef struct {
    s16 x, y, z;
    u16 radius;
} ModelBoundingSphere;

/* Sweep query/result state. start/end/radius/direction describe the
 * segment being swept; length is its length (@+0x58). hit/dist/pos are
 * the triangle-sweep result (hit flag, distance along the segment and
 * hit position), mesh/tri the model and triangle that were hit, ny the
 * hit plane's normal Y, and hitObject the object-list node recorded
 * for a hit in the world-space copy. */
typedef struct {
    f32 start[3];
    f32 end[3];
    f32 radius;
    f32 direction[3];
    u8 pad28[0x30];
    f32 length;
    u8 pad5C[0x1C];
    s32 hit;
    f32 dist;
    f32 pos[3];
    void *mesh;
    void *tri;
    f32 ny;
    void *hitObject;
    f32 t;
} SweepState;

/* Collidable model: bounding sphere at +0x0C (read with the mesh
 * triangles/planes at +0x14.. by sweep_test_tris through
 * gActiveModel), triangle count at +0x30. */
typedef struct {
    u8 pad00[0x0C];
    ModelBoundingSphere boundingSphere;
    u8 pad14[0x1C];
    u16 triCount;
} SweepModel;

/* Object that can be swept against: 3x4 transform at +0x34 (three
 * rotation rows and a translation row), its model at +0x64, and flags
 * at +0x7E (bit 0: collidable for this sweep; bit 0x200: skipped
 * while trace mode 8 is on). */
typedef struct {
    u8 pad00[0x34];
    f32 matrix[4][3];
    SweepModel *model;
    u8 pad68[0x16];
    u16 flags;
} CollidableObject;

extern SweepModel *gActiveModel;
extern SweepState gSweepState;
extern SweepState gSavedWorldSweepState;
extern s32 gTraceMode;
s32 is_sweep_segment_near_sphere(void *);
void sweep_test_tris(s32, u16);
void transform_segment_to_object_space(SweepState *, CollidableObject *, SweepState *);
void prepare_sweep_for_tri_test(SweepState *, CollidableObject *, SweepState *);

/**
 * Sweeps the current segment against one collidable object; called
 * for each flagged object by sweep_flagged_objects, which has saved the
 * world-space sweep state in gSavedWorldSweepState (gSweepState is
 * the object-space scratch copy, restored from the saved copy after
 * the iteration).
 *
 * Objects whose flags clear bit 0 - or, in trace mode 8, that carry
 * bit 0x200 - are skipped. The world segment is transformed into
 * object space, the model's bounding sphere is tested as a
 * broadphase, and if it comes near, the sweep is prepared and run
 * against the model's triangles. On a hit (object-space hit flag 1)
 * the hit position is transformed back to world space with the
 * object's matrix and the hit flag, distance and triangle are copied
 * into the saved world state tagged with this object-list node.
 */
void sweep_segment_against_object(void *objectNode, CollidableObject *object)
{
    if ((object->flags & 1) && (!(gTraceMode & 8) || !(object->flags & 0x200))) {
        gActiveModel = object->model;
        transform_segment_to_object_space(&gSavedWorldSweepState, object, &gSweepState);
        gSweepState.dist = gSavedWorldSweepState.dist;
        if (is_sweep_segment_near_sphere(&object->model->boundingSphere)) {
            prepare_sweep_for_tri_test(&gSavedWorldSweepState, object, &gSweepState);
            sweep_test_tris(0, gActiveModel->triCount);
            if (gSweepState.hit == 1) {
                f32 *hitPos = gSweepState.pos;
                f32 *matrix = &object->matrix[0][0];
                f32 *worldPos = gSavedWorldSweepState.pos;

                worldPos[0] = hitPos[0] * matrix[0] + hitPos[1] * matrix[1] + hitPos[2] * matrix[2] + matrix[9];
                worldPos[1] = hitPos[0] * matrix[3] + hitPos[1] * matrix[4] + hitPos[2] * matrix[5] + matrix[10];
                worldPos[2] = hitPos[0] * matrix[6] + hitPos[1] * matrix[7] + hitPos[2] * matrix[8] + matrix[11];
                gSavedWorldSweepState.hit = gSweepState.hit;
                gSavedWorldSweepState.dist = gSweepState.dist;
                gSavedWorldSweepState.tri = gSweepState.tri;
                gSavedWorldSweepState.hitObject = objectNode;
                gSavedWorldSweepState.mesh = gSweepState.mesh;
            }
        }
    }
}
