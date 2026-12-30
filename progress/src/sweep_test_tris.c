typedef struct { f32 x, y, z; } Vec3;
typedef struct { s16 x, y, z; } SVec3;
typedef struct {
    u8 count;
    u8 flags;
    u8 pad02[4];
    u16 first;
    u16 plane;
    s16 center[3];
    u16 radius;
} SweepTri;

typedef struct {
    Vec3 n;
    f32 w;
} SweepPlane;

typedef struct {
    u8 pad00[0x14];
    SweepTri *tris;
    void *verts;
    SweepPlane *planes;
} SweepMesh;

typedef struct {
    f32 start[3];
    f32 end[3];
    f32 radius;
    f32 dir[3];
    u8 pad28[0x30];
    f32 length;
    u8 pad5C[0x1C];
    s32 hit;
    f32 dist;
    f32 pos[3];
    SweepMesh *mesh;
    SweepTri *tri;
    f32 ny;
    u8 pad98[4];
    f32 t;
} SweepState;

extern s32 gTraceActive;
extern SweepMesh *gActiveModel;
extern SweepState gSweepState;
extern s32 gTraceAnyHitOnly;
extern s32 gTraceMode;

s32 sphere_hits_tri(SweepTri *, f32 *, f32);
void sweep_test_start(s32, s32);

static inline f32 PLANE_DIST(SweepPlane *p, f32 *v) {
    return v[0] * p->n.x + v[1] * p->n.y + v[2] * p->n.z + p->w;
}

static inline void vecSub(Vec3 *out, s16 *a, f32 *b) {
    out->x = (f32)a[0] - b[0];
    out->y = (f32)a[1] - b[1];
    out->z = (f32)a[2] - b[2];
}

static inline void vecMA(f32 *out, f32 *a, f32 *b, f32 t) {
    out[0] = a[0] + b[0] * t;
    out[1] = a[1] + b[1] * t;
    out[2] = a[2] + b[2] * t;
}

/**
 * Sweeps the current query through a range of the active mesh's triangles and keeps the closest hit in
 * gSweepState. It filters triangles by the trace mode, clips the segment against each triangle's
 * plane, confirms candidates with a sphere/triangle test and records distance, position, plane normal,
 * mesh and triangle - or, when the sweep's start point is already inside the mesh, a hit at distance
 * 0.
 */
void sweep_test_tris(s32 first, s32 count) {
    f32 pos[3];
    Vec3 delta;
    f32 scratch[4];
    SweepTri *tri;
    SweepPlane *plane;
    f32 radius;
    f32 radiusSq;
    f32 dist, ny;
    s32 requiredFlags = 0;
    s32 skipMask;
    s32 crossed;

    if (gTraceActive == 1) {
        sweep_test_start(first, count);
        return;
    }
    skipMask = 1;
    if (gTraceMode & 4) skipMask = 0;
    if (gTraceMode & 0x10) {
        requiredFlags = 0x22;
    }
    tri = &gActiveModel->tris[first];
    radius = gSweepState.radius;
    for (count--; count != -1; count--) {
        if (requiredFlags != 0 && !((tri->flags & 0x7F) & requiredFlags)) {
            tri++;
            continue;
        }
        if ((tri->flags & 0x7F) & skipMask) {
            tri++;
            continue;
        }
        plane = &gActiveModel->planes[tri->plane];
        scratch[0] = PLANE_DIST(plane, gSweepState.start);
        if (scratch[0] > 0.0f) {
            tri++;
            continue;
        }
        scratch[1] = PLANE_DIST(plane, gSweepState.end);
        if (scratch[1] < scratch[0]) {
            tri++;
            continue;
        }
        scratch[0] = fabsf(scratch[0]);
        if (scratch[1] > 0.0f) {
            crossed = 1;
        } else {
            scratch[1] = fabsf(scratch[1]);
            crossed = 0;
        }
        if (scratch[0] < radius || scratch[1] < radius || crossed) {
            if (scratch[0] > radius) {
                if (crossed) {
                    scratch[2] = (scratch[0] - radius) / (scratch[0] + scratch[1]);
                } else {
                    scratch[2] = ((scratch[0] - scratch[1]) - (radius - scratch[1])) / (scratch[0] - scratch[1]);
                }
                dist = gSweepState.length * scratch[2];
                if (dist < gSweepState.dist) {
                    vecMA(pos, gSweepState.start, gSweepState.dir, scratch[2]);
                    radiusSq = (f32)tri->radius + radius;
                    radiusSq = radiusSq * radiusSq;
                    vecSub(&delta, tri->center, pos);
                    scratch[3] = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                    if (scratch[3] < radiusSq && sphere_hits_tri(tri, pos, gSweepState.radius)) {
                        gSweepState.hit = 1;
                        if (gTraceAnyHitOnly != 0) return;
                        gSweepState.ny = plane->n.y;
                        gSweepState.dist = dist;
                        gSweepState.tri = tri;
                        gSweepState.pos[0] = pos[0];
                        gSweepState.pos[1] = pos[1];
                        gSweepState.pos[2] = pos[2];
                        gSweepState.mesh = gActiveModel;
                        gSweepState.t = scratch[2];
                    }
                }
            } else {
                radiusSq = (f32)tri->radius + radius;
                    radiusSq = radiusSq * radiusSq;
                vecSub(&delta, tri->center, gSweepState.start);
                scratch[3] = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                if (scratch[3] < radiusSq && sphere_hits_tri(tri, gSweepState.start, radius)) {
                    gSweepState.hit = 1;
                    if (gTraceAnyHitOnly == 0) {
                        gSweepState.ny = plane->n.y;
                        gSweepState.dist = 0.0f;
                        gSweepState.tri = tri;
                        gSweepState.pos[0] = gSweepState.start[0];
                        gSweepState.pos[1] = gSweepState.start[1];
                        gSweepState.pos[2] = gSweepState.start[2];
                        gSweepState.mesh = gActiveModel;
                    }
                    return;
                }
            }
        }
        tri++;
    }
}
