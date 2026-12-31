typedef struct { f32 x, y, z; } TrailVec;
typedef struct {
    TrailVec trail[30];
    TrailVec vel[30];
    TrailVec spin, angle, pos, offset;
} TrailArm;
typedef struct { TrailArm arms[10]; f32 size; } Trail;
typedef struct { s32 cur; s32 unk4; Trail trails[1]; } TrailSet;
typedef struct { s16 x, y, z; s16 flag; s16 s, t; u32 color; } TrailVtx;
typedef struct {
    u8 pad0[0x4C];
    f32 scale;
    f32 life;
    f32 left;
    f32 count;
    u8 pad5C[0x17];
    s8 index;
} TrailObj;
extern TrailSet *gTrailSet;
extern s32 *gLoadedObject;
extern s32 D_80036B9C;
void *alloc_vertices(s32);
/* Builds a display list for a textured vertex strip and links it into the right list. */
s32 emit_textured_strip(void *, u32, s32, s32 *, void *);

static inline void setPos(TrailVtx *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void setRest(TrailVtx *v, u32 color)
{
    v->flag = 0;
    v->s = v->t = 0;
    v->color = color;
}

/**
 * Builds and submits one frame of ribbon geometry for a trail emitter: it walks the ring buffer of
 * saved positions for each of the trail's ten arms and writes a quad strip of vertices whose width
 * tapers along the trail, then hands those vertices to the textured-strip display list builder.
 * Returns early when the trail is unset, too short, or has no life left.
 */
void draw_trail(TrailObj *obj)
{
    Trail *trail;
    TrailVtx *verts;
    TrailArm *arm;
    u32 total, segs, armIdx, seg, vtxIndex;
    s32 head;
    u32 color;
    u32 alphaBits, alphaInt;
    f32 alpha, size, step, halfWidth;
    f32 ax, ay, az, bx, by, bz;

    if (gTrailSet == NULL) {
        return;
    }
    trail = &gTrailSet->trails[obj->index];
    if (obj->count++ >= 30.0f) {
        obj->count = 30.0f;
    }
    segs = (u32) obj->count - 1;
    if (segs < 2) {
        return;
    }
    if (obj->life != -1.0f) {
        if (obj->left == 0.0f) {
            return;
        }
        alpha = obj->left / obj->life * 255.0f;
    } else {
        alpha = 200.0f;
    }
    gLoadedObject = &D_80036B9C;
    alphaInt = alpha;
    alphaBits = alphaInt;
    color = ((u8 *) &alphaBits)[3] + 0x6415DA00;
    size = (trail->size + 6.0f) * obj->scale * 0.01f;
    step = size / (segs + 1);
    for (armIdx = 0, arm = trail->arms; armIdx < 10; armIdx++, arm++) {
        verts = alloc_vertices(segs * 4);
        if (verts == NULL) {
            return;
        }
        halfWidth = size;
        head = gTrailSet->cur;
        seg = 0;
        vtxIndex = 0;
        bx = arm->trail[head].x;
        by = arm->trail[head].y;
        bz = arm->trail[head].z;
        ax = bx;
        ay = by;
        az = bz;
        if (segs != 0) {
 total = segs;
 do {
            setPos(&verts[vtxIndex], bx, by, bz);
            setPos(&verts[vtxIndex + 1], ax, ay, az);
            head++;
            if (head == 30) {
                head = 0;
            }
            halfWidth -= step;
            bx = arm->trail[head].x;
            by = arm->trail[head].y;
            bz = arm->trail[head].z;
            ax = bx;
            ay = by;
            az = bz;
            bx += halfWidth;
            by += halfWidth;
            bz += halfWidth;
            ax -= halfWidth;
            ay -= halfWidth;
            az -= halfWidth;
            setPos(&verts[vtxIndex + 2], ax, ay, az);
            setPos(&verts[vtxIndex + 3], bx, by, bz);
            setRest(&verts[vtxIndex], color);
            setRest(&verts[vtxIndex + 1], color);
            setRest(&verts[vtxIndex + 2], color);
            setRest(&verts[vtxIndex + 3], color);
 seg++;
            vtxIndex += 4;
 } while (seg < total);
 }
        emit_textured_strip(verts, vtxIndex, 4, gLoadedObject, obj);
    }
}
