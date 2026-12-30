typedef struct { f32 x, y, z; } Vec3f;

typedef struct {
    Vec3f start;
    Vec3f end;
    f32 radius;
    Vec3f direction;
    Vec3f startMin;
    Vec3f startMax;
    Vec3f endMin;
    Vec3f endMax;
    f32 length;
    u8 pad5C[0xC];
    Vec3f mid;
    f32 halfLength;
    s32 hit;
    s32 pad7C;
    Vec3f prevEnd;
    u8 pad8C[0xC];
    s32 hitObject;
} SweepState;

typedef struct { u8 pad[0x58]; f32 length; } SweepLengthView;

extern s32 gTraceAnyHitOnly;

/**
 * Prepares the object-space sweep state for the triangle test. Saves the
 * current end point, expands the start and end points by the sweep radius
 * into bounding boxes, computes the segment midpoint and half-length, takes
 * the length from the saved world-space state and clears the any-hit-only
 * trace flag plus the hit flag and recorded hit object. The middle (object)
 * argument is unused.
 */
void prepare_sweep_for_tri_test(SweepLengthView *savedWorldState, void *object, SweepState *state) {
    state->prevEnd.x = state->end.x;
    state->prevEnd.y = state->end.y;
    state->prevEnd.z = state->end.z;
    state->startMin.x = state->start.x - state->radius;
    state->startMin.y = state->start.y - state->radius;
    state->startMin.z = state->start.z - state->radius;
    state->endMin.x = state->end.x - state->radius;
    state->endMin.y = state->end.y - state->radius;
    state->endMin.z = state->end.z - state->radius;
    state->startMax.x = state->start.x + state->radius;
    state->startMax.y = state->start.y + state->radius;
    state->startMax.z = state->start.z + state->radius;
    state->endMax.x = state->end.x + state->radius;
    state->endMax.y = state->end.y + state->radius;
    state->endMax.z = state->end.z + state->radius;
    state->mid.x = state->start.x + state->direction.x * 0.5f;
    state->mid.y = state->start.y + state->direction.y * 0.5f;
    state->mid.z = state->start.z + state->direction.z * 0.5f;
    state->halfLength = state->length * 0.5f;
    state->length = savedWorldState->length;
    gTraceAnyHitOnly = 0;
    state->hit = 0;
    state->hitObject = 0;
}
