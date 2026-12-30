typedef struct {
    s16 x, y, z;
} S16Vec3;

typedef struct {
    u8 pad_00[0x18];
    S16Vec3 *verts;
} Model;

typedef struct {
    f32 m[3][3];
    f32 t[3];
} Mtx43;

typedef struct {
    u8 pad_00[0x3C];
    Mtx43 mtx;
} View;

typedef struct {
    u8 pad_00[0xC];
    s32 flags;
} TransitionPoint;

extern View *gView;
extern TransitionPoint *gTransitionPoints;

/**
 * Tests a slice of a model against the view frustum. Each of the count
 * vertices starting at start in model->verts is transformed by the
 * rotation/translation in gView->mtx; per-vertex clip flags are computed
 * from the transformed x/y against w (bit 1: x > w, bit 2: x < -w,
 * bit 4: y < -w, bit 8: y > w) and stored into successive
 * gTransitionPoints entries. Returns 0 if some clip bit is set on every
 * vertex (fully outside), 1 if no vertex is clipped (fully inside), and
 * 2 if the slice is only partially clipped.
 */
s32 test_model_against_view_frustum(Model *model, u16 start, u16 count) {
    s16 orFlags = 0;
    s16 andFlags = 0xFF;
    TransitionPoint *transitionOut = gTransitionPoints;
    Mtx43 *viewMatrix = &gView->mtx;
    S16Vec3 *vertex = &model->verts[start];
    f32 m00 = viewMatrix->m[0][0];
    f32 m01 = viewMatrix->m[0][1];
    f32 m02 = viewMatrix->m[0][2];
    f32 tx = viewMatrix->t[0];
    f32 m10 = viewMatrix->m[1][0];
    f32 m11 = viewMatrix->m[1][1];
    f32 m12 = viewMatrix->m[1][2];
    f32 ty = viewMatrix->t[1];
    f32 m20 = viewMatrix->m[2][0];
    f32 m21 = viewMatrix->m[2][1];
    f32 m22 = viewMatrix->m[2][2];
    f32 tz = viewMatrix->t[2];
    s32 i;

    for (i = 0; i < count;) {
        f32 x = vertex->x;
        f32 y = vertex->y;
        f32 z = vertex->z;
        f32 w = x * m20 + y * m21 + z * m22 + tz;
        f32 cx = x * m00 + y * m01 + z * m02 + tx;
        f32 cy;
        s32 clip = 0;

        if (w < cx) {
            clip = 1;
        }
        if (cx < -w) {
            clip |= 2;
        }
        cy = x * m10 + y * m11 + z * m12 + ty;
        if (w < cy) {
            clip |= 8;
        }
        if (cy < -w) {
            clip |= 4;
        }
        transitionOut->flags = clip;
        andFlags &= clip;
        orFlags |= clip;
        i++;
        vertex++;
        transitionOut++;
    }

    if (andFlags) {
        return 0;
    }
    if (!orFlags) {
        return 1;
    }
    return 2;
}
