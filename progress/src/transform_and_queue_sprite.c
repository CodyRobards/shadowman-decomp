extern s32 queue_primitive();

typedef struct {
    f32 x, y, z;
} SpriteVec3;

typedef struct {
    f32 m[3][3];
    f32 t[3];
} SpriteMatrix;

/* View struct: 3x3 rotation + translation matrix at +0x3C, Y scale at +0x104. */
typedef struct {
    u8 pad0[0x3C];
    SpriteMatrix mtx;
    u8 pad6C[0x98];
    f32 scaleY;
} SpriteView;

/* One quad vertex: xyz coordinates at +0, rest (flag/uv/colour) untouched here. */
typedef struct {
    u16 xyz[3];
    u8 pad6[10];
} SpriteVertex;

extern s32 gLoadedObject;
extern u8 D_80058E68[];
extern SpriteView *gView;

static inline void transform_point_by_matrix(SpriteMatrix *matrix, SpriteVec3 *vec, SpriteVec3 *outVec) {
    f32 x = vec->x;
    f32 x0 = x * matrix->m[0][0];
    f32 y = vec->y;
    f32 x1 = y * matrix->m[0][1];
    f32 y0 = x * matrix->m[1][0];
    f32 y1 = y * matrix->m[1][1];
    f32 z = vec->z;
    f32 ty = y0 + y1 + z * matrix->m[1][2] + matrix->t[1];
    f32 x2 = z * matrix->m[0][2];
    f32 tx = matrix->t[0];
    f32 z0, z1, z2;

    outVec->y = ty;
    z0 = x * matrix->m[2][0];
    z1 = y * matrix->m[2][1];
    z2 = z * matrix->m[2][2];
    { f32 tz = z0 + z1 + z2 + matrix->t[2];
    outVec->x = x0 + x1 + x2 + tx;
    outVec->z = tz; }
}

/**
 * Transforms the particle's world position by the view matrix (scaling Y by the view's
 * scaleY), adds the resulting screen offset to the four quad vertices, and queues them
 * as a 4-vertex primitive (kind 2) for the current frame of the loaded object. Does
 * nothing when no object is loaded; the mode argument is unused by this function.
 */
void transform_and_queue_sprite(SpriteVertex *verts, s32 frameIndex, s32 mode, SpriteVec3 *worldPos) {
    SpriteVec3 viewPos;
    s16 screenOffset[3];
    s32 i;

    if (gLoadedObject != 0) {
        transform_point_by_matrix(&gView->mtx, worldPos, &viewPos);
        viewPos.y *= gView->scaleY;
        screenOffset[0] = viewPos.x;
        screenOffset[2] = viewPos.z;
        screenOffset[1] = viewPos.y;
        for (i = 0; i < 4; i++) {
            verts[i].xyz[0] += screenOffset[0];
            verts[i].xyz[1] += screenOffset[1];
            verts[i].xyz[2] += screenOffset[2];
        }
        queue_primitive(verts, 0, D_80058E68, 4, 2, gLoadedObject + frameIndex * 16);
    }
}
