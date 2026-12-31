/* 3D vector used for light and model geometry. */
typedef struct { f32 x, y, z; } Vec;
/* Model vertex position stored as 16-bit coordinates. */
typedef struct { s16 x, y, z; } SVec;
/* Transform matrix: 3 rotation rows plus a translation vector. */
typedef struct { f32 m[3][3]; Vec t; } Mtx43;
/* A cone spot light: world position, range, inner/outer cone radii, peak
 * intensity and a rotation matrix whose third column is the direction it points. */
typedef struct { Vec pos; f32 range, outer, inner, intensity; f32 m[3][3]; } Spot;
/* One corner of a model: v indexes the model's vertices, c its shades. */
typedef struct { u16 v, st, c; } Corner;
/* A palette shade entry the light brightens. */
typedef struct { u8 pad0[4]; u8 r, g, b, a; } Shade;
/* Model geometry: bounding sphere centre, the vertex/corner/shade arrays and counts. */
typedef struct {
    u8 pad00[0xC];
    SVec center;
    u16 radius;
    u8 pad14[4];
    SVec *verts;
    u8 pad1C[4];
    Corner *corners;
    u8 pad24[4];
    Shade *shades;
    u8 pad2C[6];
    u16 numVerts;
    u16 num34;
    u16 numCorners;
} Model;
/* A placed instance: world position, transform matrix and the model it draws. */
typedef struct { u8 pad00[0x24]; Vec pos; u8 pad30[4]; Mtx43 m; Model *model; } Instance;
u8 *alloc_buffer(s32);
void free_buffer(void *);
void transform_vec3(Vec *, Vec *, Mtx43 *);
void transform_point_to_local(Vec *, Vec *, Mtx43 *);

/**
 * Adds one spot light's contribution to an instance's model shades.
 *
 * Rejects the instance when its bounding sphere is outside the light's reach or
 * behind it, then brings the light into the instance's local space and tests
 * every vertex against the cone: each vertex's falloff (0..255) goes into a
 * scratch buffer, and non-zero values are added to the corner shades, clamped at
 * 255. The scratch buffer is only released when something was lit.
 */
void apply_spot_light_to_instance(Instance *obj, Spot *spot)
{
    Vec dir, pos, d;
    Model *model = obj->model;
    s32 litCount = 0;
    u8 *buf = alloc_buffer(model->numVerts);
    u8 *out = buf;
    /* t and r are reused scratch: squared distance/squared limit first, then falloff/range. */
    f32 t, r, dot, slope, maxLight, inner, invRange;
    SVec *vert;
    s32 vertsLeft;

    if (buf == NULL) return;
    dir.x = spot->m[0][2];
    dir.y = spot->m[1][2];
    dir.z = spot->m[2][2];
    d.x = model->center.x + obj->pos.x - spot->pos.x;
    d.y = model->center.y + obj->pos.y - spot->pos.y;
    d.z = model->center.z + obj->pos.z - spot->pos.z;
    dot = dir.x * d.x + dir.y * d.y + dir.z * d.z;
    r = model->radius + spot->range;
    r *= r;
    t = d.x * d.x + d.y * d.y + d.z * d.z;
    if (t > r) return;
    if (dot < 0.0f) {
        t = dot * dot;
        r = (f32)model->radius * (f32)model->radius;
        if (t > r) return;
    }
    r = spot->range;
    slope = (spot->outer - spot->inner) / r;
    inner = spot->inner;
    maxLight = spot->intensity * 255.0f;
    transform_vec3(&dir, &dir, &obj->m);
    invRange = 1.0f / r;
    pos = spot->pos;
    transform_point_to_local(&pos, &pos, &obj->m);
    vertsLeft = model->numVerts;
    vert = model->verts;
        while (--vertsLeft != -1) {
        s32 amount;
        d.x = vert->x - pos.x;
        d.y = vert->y - pos.y;
        d.z = vert->z - pos.z;
        dot = dir.x * d.x + dir.y * d.y + dir.z * d.z;
        amount = 0;
        if (dot > 50.0f && dot < r) {
            f32 perpDist2, coneRadius;
            perpDist2 = d.x * d.x + d.y * d.y + d.z * d.z - dot * dot;
            if (perpDist2 < 0.0f) perpDist2 = 0.0f;
            coneRadius = inner + dot * slope;
            if (perpDist2 < coneRadius * coneRadius) {
                t = 1.0f - sqrtf(perpDist2) / coneRadius;
                t *= t;
                t *= 1.0f - dot * invRange;
                t *= maxLight;
                amount = t;
                if (amount) litCount++;
            }
        }
        *out++ = amount;
        vert++;
    }
    if (litCount) {
        Corner *corner = model->corners;
        Shade *shades = model->shades;
        s32 cornersLeft = model->numCorners;
        while (--cornersLeft != -1) {
            s32 amount = buf[corner->v];
            if (amount) {
                Shade *shade = &shades[corner->c];
                s32 total;
                total = shade->r + amount;
                if (total > 255) total = 255;
                shade->r = total;
                total = shade->g + amount;
                if (total > 255) total = 255;
                shade->g = total;
                total = shade->b + amount;
                if (total > 255) total = 255;
                shade->b = total;
            }
            corner++;
        }
        free_buffer(buf);
    }
}
