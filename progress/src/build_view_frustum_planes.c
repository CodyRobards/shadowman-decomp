void *func_80233CD8(s32, s32);
void make_plane_from_points(void *, void *, void *, void *);
void transform_vector_by_matrix(f32, f32, f32, void *, void *);
extern s32 gActiveModelId;
extern char gFrustumPlanes[];
extern void *gActiveObject;
extern s32 gObjectList;
typedef struct { f32 x, y, z; } V780;
typedef struct { char pad0[0x24]; V780 pos; } O780;
typedef struct {
    V780 pos;
    char padC[0x24];
    V780 d;
    char pad3C[0x30];
    f32 mtx[9];
    char pad90[0x3C];
    f32 unkCC;
    f32 unkD0;
} S780;
extern S780 *gView;

/**
 * Builds the four side planes of the view frustum for the active object.
 * Finds the object by model id (func_80233CD8 is locate_object_by_model_id; this file keeps its
 * legacy prototype name), forms the camera-relative origin (gView->d = gView->pos - object pos),
 * transforms the four rectangle corners (+/-1, +/-edgeRatio, 1) by the view matrix and shifts them
 * by that origin, then writes a plane through the origin and each adjacent corner pair into
 * consecutive gFrustumPlanes records (0x28 bytes each). edgeRatio is gView->unkD0 / gView->unkCC.
 * The duplicate gActiveObject stores are kept exactly as in the original.
 */
void build_view_frustum_planes(void) {
    V780 origin, cornerA, cornerB, cornerC, cornerD;
    O780 *activeObject;
    f32 unit;
    f32 edgeRatio;

    activeObject = func_80233CD8(gObjectList, gActiveModelId);
    unit = 1.0f;
    gActiveObject = activeObject;
    gView->d.x = gView->pos.x - activeObject->pos.x;
    gActiveObject = activeObject;
    gView->d.y = gView->pos.y - activeObject->pos.y;
    gView->d.z = gView->pos.z - activeObject->pos.z;
    edgeRatio = gView->unkD0 / gView->unkCC;
    origin.x = gView->d.x;
    origin.y = gView->d.y;
    origin.z = gView->d.z;
    transform_vector_by_matrix(unit, edgeRatio, unit, &cornerA, gView->mtx);
    cornerA.x += gView->d.x;
    cornerA.y += gView->d.y;
    cornerA.z += gView->d.z;
    transform_vector_by_matrix(unit, -edgeRatio, unit, &cornerB, gView->mtx);
    cornerB.x += gView->d.x;
    cornerB.y += gView->d.y;
    cornerB.z += gView->d.z;
    transform_vector_by_matrix(-unit, -edgeRatio, unit, &cornerC, gView->mtx);
    cornerC.x += gView->d.x;
    cornerC.y += gView->d.y;
    cornerC.z += gView->d.z;
    transform_vector_by_matrix(-unit, edgeRatio, unit, &cornerD, gView->mtx);
    cornerD.x += gView->d.x;
    cornerD.y += gView->d.y;
    cornerD.z += gView->d.z;
    make_plane_from_points(&origin, &cornerA, &cornerB, gFrustumPlanes);
    make_plane_from_points(&origin, &cornerC, &cornerD, gFrustumPlanes + 0x28);
    make_plane_from_points(&origin, &cornerD, &cornerA, gFrustumPlanes + 0x50);
    make_plane_from_points(&origin, &cornerB, &cornerC, gFrustumPlanes + 0x78);
}
