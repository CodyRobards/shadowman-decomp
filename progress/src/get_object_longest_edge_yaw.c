typedef struct { f32 x, y, z; } V880C;
typedef struct { s16 x, y, z; } P880C;
typedef struct { u16 v, a, b; } F880C;
typedef struct { f32 x, y, z, w; } B880C;
typedef struct {
    u8 pad0[0x18];
    P880C *verts;
    B880C *boxes;
    F880C *faces;
} M880C;
typedef struct { u8 count; u8 pad1[5]; u16 first; u16 box; } O880C;
extern M880C *gActiveModel;
extern M880C *D_8006A59C;

/**
 * Yaw of an object's longest edge. If the object's box offset (x, z) is
 * nonzero it is used directly; otherwise the longest edge between the
 * object's consecutive faces is found and normalized. The result is the
 * two-argument angle call (the symbol named sqrtf is really an
 * atan2-style routine - the casts below are match-required) scaled by a
 * float constant, plus an offset constant on the longest-edge path.
 */
f32 get_object_longest_edge_yaw(O880C *obj) {
    f32 bestDx = 0.0f;
    f32 maxLenSq = 0.0f;
    f32 bestDz = 0.0f;
    M880C *model;
    V880C edgeStart, edgeEnd;
    f32 edgeDx, edgeDz, edgeLenSq, boxX, boxZ;
    s32 edgeIndex;

    if (obj == NULL) {
        return 0.0f;
    }
    model = D_8006A59C;
    boxX = model->boxes[obj->box].x;
    boxZ = model->boxes[obj->box].z;
    if (boxX == 0.0f && boxZ == 0.0f) {
        gActiveModel = model;
        for (edgeIndex = 0; edgeIndex < obj->count - 1; edgeIndex++) {
            s32 vertA = model->faces[obj->first + edgeIndex].v;
            s32 vertB;
            edgeStart.x = model->verts[vertA].x;
            edgeStart.y = model->verts[vertA].y;
            edgeStart.z = model->verts[vertA].z;
            vertB = model->faces[obj->first + edgeIndex + 1].v;
            edgeEnd.x = model->verts[vertB].x;
            edgeEnd.y = model->verts[vertB].y;
            edgeEnd.z = model->verts[vertB].z;
            edgeDx = edgeEnd.x - edgeStart.x;
            edgeDz = edgeEnd.z - edgeStart.z;
            edgeLenSq = edgeDx * edgeDx + edgeDz * edgeDz;
            if (maxLenSq < edgeLenSq) {
                maxLenSq = edgeLenSq;
                bestDx = edgeDx;
                bestDz = edgeDz;
            }
        }
        if (maxLenSq != 0.0f) {
            f32 bestLen = __builtin_sqrtf(maxLenSq);
            bestDz = bestDz / bestLen;
            bestDx = bestDx / bestLen;
            return ((f32 (*)(f32, f32))sqrtf)(bestDx, bestDz) * *(f32 *)0x218578 + *(f32 *)0x21857C;
        }
    }
    return ((f32 (*)(f32, f32))sqrtf)(boxX, boxZ) * *(f32 *)0x218580;
}
