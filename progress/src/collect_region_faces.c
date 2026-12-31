typedef struct {
    u16 faceStart;
    u16 faceCount;
    u16 vertexStart;
    u16 vertexCount;
    u8 pad08[2];
    u8 countA;
    u8 countB;
    u8 pad0C[0x18];
    u8 countC;
} Region;

typedef struct {
    u8 count;
    u8 flags;
    u8 material;
    u8 pad03;
    u16 previous;
    u16 indexStart;
    u16 plane;
    u8 pad0A[8];
} Face;

typedef struct { u16 vertex; u16 pad02[2]; } Index;
typedef struct { f32 x, y, z, d; } Plane;
typedef struct { u8 pad00[0xC]; s32 flags; } Clip;
typedef struct { u8 type; u8 pad01; u16 previous; u8 pad04[0xC]; } Material;

typedef struct {
    u8 pad00[0x14];
    Face *faces;
    void *vertices;
    Plane *planes;
    Index *indices;
} Model;

typedef struct {
    u8 pad00[0x30];
    f32 x, y, z;
} View;

extern Material *gLoadedObject;
extern u16 D_800591F0, D_800591F2, D_800591F4;
extern u16 gMaterialFaceHeadIndex[];
extern u16 D_80059400, D_80059402, D_80059404, D_8005941C;
extern View *gView;
extern Clip *gTransitionPoints;
extern Model *gActiveModel;
s32 test_model_against_view_frustum(Model *, u16, u16);

static inline void link_face(Face *face, s32 index)
{
    face->previous = gMaterialFaceHeadIndex[face->material];
    if ((s16)face->previous == -1) {
        switch (gLoadedObject[face->material].type) {
        case 0:
            gLoadedObject[face->material].previous = D_80059400;
            D_80059400 = face->material; D_800591F0 += 13;
            break;
        case 1:
            gLoadedObject[face->material].previous = D_80059402;
            D_80059402 = face->material; D_800591F2 += 7;
            break;
        case 2:
            gLoadedObject[face->material].previous = D_80059404;
            D_80059404 = face->material; D_800591F4 += 13;
            break;
        }
    }
    gMaterialFaceHeadIndex[face->material] = index;
}

/**
 * Walks one region's faces of the active model and collects the visible ones into per-material render
 * lists. It first charges the region's per-material counts, optionally runs a vertex clip test, then
 * back-face culls each face against the view plane. Faces that pass are linked into their material's
 * list (initialising that material on first use) and tallied into a running total.
 */
void collect_region_faces(Region *region, u8 checkClip)
{
    Model *model;
    View *view;
    f32 x, y, z;
    s32 clipResult;
    s32 start;
    s32 remaining;
    s32 faceIndex;
    s32 total;
    Face *face;
    Plane *plane;
    Index *entry;
    Material *material;
    s32 count;
    s32 mask;

    D_800591F0 += region->countA;
    D_800591F2 += region->countB;
    D_800591F4 += region->countC;

    model = gActiveModel;
    view = gView;
    x = view->x;
    y = view->y;
    z = view->z;
    if (checkClip) {
        clipResult = test_model_against_view_frustum(model, region->vertexStart, region->vertexCount);
        if (clipResult == 0) {
            return;
        }
        if (clipResult == 1) {
            checkClip = 0;
        }
    }
    start = region->faceStart;
    face = &model->faces[start];
    total = 0;
    if (checkClip) {
        remaining = region->faceCount;
        faceIndex = start;
        if (remaining != 0) {
            do {
                if (!(face->flags & 4)) {
                    plane = &model->planes[face->plane];
                    if (!(plane->x*x + plane->y*y + plane->z*z + plane->d >= 0.0f)) {
                        mask = 0xFF;
                        entry = &model->indices[face->indexStart];
 for (count = face->count; count != 0; count--, entry++) { mask &= gTransitionPoints[entry->vertex - region->vertexStart].flags; }
 if (mask == 0) {
                            total += face->count;
                            link_face(face, faceIndex);
                        }
                    }
                }
                faceIndex++;
                face++;
            } while (--remaining != 0);
        }
    } else {
        remaining = region->faceCount;
        faceIndex = start;
        if (remaining != 0) {
            do {
                if (!(face->flags & 4)) {
                    plane = &model->planes[face->plane];
                    if (!(plane->x*x + plane->y*y + plane->z*z + plane->d >= 0.0f)) {
                        {
                            u16 prev = gMaterialFaceHeadIndex[face->material];
                            s32 faceCount = face->count;
                            s32 nextCount;
                            s32 nextCount_2;
                            s32 nextCount_3;
                            s32 nextCount_4;
                            s32 materialIndex;
                        
                            face->previous = prev;
                            total += faceCount;
                            if ((s16)prev == -1) {
                                switch (gLoadedObject[face->material].type) {
                                case 0:
                                    gLoadedObject[face->material].previous = D_80059400;
                                    nextCount_2 = D_800591F0;
                                    materialIndex = face->material;
                                    D_800591F0 = nextCount_2 + 13;
                                    D_80059400 = materialIndex;
                                    break;
                                case 1:
                                    gLoadedObject[face->material].previous = D_80059402;
                                    nextCount_3 = D_800591F2;
                                    materialIndex = face->material;
                                    D_800591F2 = nextCount_3 + 7;
                                    D_80059402 = materialIndex;
                                    break;
                                case 2:
                                    gLoadedObject[face->material].previous = D_80059404;
                                    nextCount_4 = D_800591F4;
                                    materialIndex = face->material;
                                    D_800591F4 = nextCount_4 + 13;
                                    D_80059404 = materialIndex;
                                    break;
                                }
                            }
                            gMaterialFaceHeadIndex[face->material] = faceIndex;
                        }
                    }
                }
                faceIndex++;
                face++;
            } while (--remaining != 0);
        }
    }
    D_8005941C += total;
}
