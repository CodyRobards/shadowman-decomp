#include "common.h"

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

extern s32 D_800311F0;
extern SweepMesh *D_80061A10;
extern SweepState D_8006A510;
extern s32 D_8006A5B0;
extern s32 D_8006A5B4;

s32 func_80241120(SweepTri *, f32 *, f32);
void func_802416BC(s32, s32);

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

void func_80240BC4(s32 first, s32 count) {
    f32 pos[3];
    Vec3 d;
    f32 e[4];
    SweepTri *tri;
    SweepPlane *plane;
    f32 radius;
    f32 r;
    f32 dist, ny;
    s32 want = 0;
    s32 skip;
    s32 crossed;

    if (D_800311F0 == 1) {
        func_802416BC(first, count);
        return;
    }
    skip = 1;
    if (D_8006A5B4 & 4) skip = 0;
    if (D_8006A5B4 & 0x10) {
        want = 0x22;
    }
    tri = &D_80061A10->tris[first];
    radius = D_8006A510.radius;
    for (count--; count != -1; count--) {
        if (want != 0 && !((tri->flags & 0x7F) & want)) {
            tri++;
            continue;
        }
        if ((tri->flags & 0x7F) & skip) {
            tri++;
            continue;
        }
        plane = &D_80061A10->planes[tri->plane];
        e[0] = PLANE_DIST(plane, D_8006A510.start);
        if (e[0] > 0.0f) {
            tri++;
            continue;
        }
        e[1] = PLANE_DIST(plane, D_8006A510.end);
        if (e[1] < e[0]) {
            tri++;
            continue;
        }
        e[0] = fabsf(e[0]);
        if (e[1] > 0.0f) {
            crossed = 1;
        } else {
            e[1] = fabsf(e[1]);
            crossed = 0;
        }
        if (e[0] < radius || e[1] < radius || crossed) {
            if (e[0] > radius) {
                if (crossed) {
                    e[2] = (e[0] - radius) / (e[0] + e[1]);
                } else {
                    e[2] = ((e[0] - e[1]) - (radius - e[1])) / (e[0] - e[1]);
                }
                dist = D_8006A510.length * e[2];
                if (dist < D_8006A510.dist) {
                    vecMA(pos, D_8006A510.start, D_8006A510.dir, e[2]);
                    r = (f32)tri->radius + radius;
                    r = r * r;
                    vecSub(&d, tri->center, pos);
                    e[3] = d.x * d.x + d.y * d.y + d.z * d.z;
                    if (e[3] < r && func_80241120(tri, pos, D_8006A510.radius)) {
                        D_8006A510.hit = 1;
                        if (D_8006A5B0 != 0) return;
                        D_8006A510.ny = plane->n.y;
                        D_8006A510.dist = dist;
                        D_8006A510.tri = tri;
                        D_8006A510.pos[0] = pos[0];
                        D_8006A510.pos[1] = pos[1];
                        D_8006A510.pos[2] = pos[2];
                        D_8006A510.mesh = D_80061A10;
                        D_8006A510.t = e[2];
                    }
                }
            } else {
                r = (f32)tri->radius + radius;
                    r = r * r;
                vecSub(&d, tri->center, D_8006A510.start);
                e[3] = d.x * d.x + d.y * d.y + d.z * d.z;
                if (e[3] < r && func_80241120(tri, D_8006A510.start, radius)) {
                    D_8006A510.hit = 1;
                    if (D_8006A5B0 == 0) {
                        D_8006A510.ny = plane->n.y;
                        D_8006A510.dist = 0.0f;
                        D_8006A510.tri = tri;
                        D_8006A510.pos[0] = D_8006A510.start[0];
                        D_8006A510.pos[1] = D_8006A510.start[1];
                        D_8006A510.pos[2] = D_8006A510.start[2];
                        D_8006A510.mesh = D_80061A10;
                    }
                    return;
                }
            }
        }
        tri++;
    }
}
