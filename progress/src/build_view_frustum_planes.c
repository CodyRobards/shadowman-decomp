void *find_object_by_id(s32, s32);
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

void build_view_frustum_planes(void) {
    V780 origin, a, b, c, d;
    O780 *obj;
    f32 s;
    f32 t;

    obj = find_object_by_id(gObjectList, gActiveModelId);
    s = 1.0f;
    gActiveObject = obj;
    gView->d.x = gView->pos.x - obj->pos.x;
    gActiveObject = obj;
    gView->d.y = gView->pos.y - obj->pos.y;
    gView->d.z = gView->pos.z - obj->pos.z;
    t = gView->unkD0 / gView->unkCC;
    origin.x = gView->d.x;
    origin.y = gView->d.y;
    origin.z = gView->d.z;
    transform_vector_by_matrix(s, t, s, &a, gView->mtx);
    a.x += gView->d.x;
    a.y += gView->d.y;
    a.z += gView->d.z;
    transform_vector_by_matrix(s, -t, s, &b, gView->mtx);
    b.x += gView->d.x;
    b.y += gView->d.y;
    b.z += gView->d.z;
    transform_vector_by_matrix(-s, -t, s, &c, gView->mtx);
    c.x += gView->d.x;
    c.y += gView->d.y;
    c.z += gView->d.z;
    transform_vector_by_matrix(-s, t, s, &d, gView->mtx);
    d.x += gView->d.x;
    d.y += gView->d.y;
    d.z += gView->d.z;
    make_plane_from_points(&origin, &a, &b, gFrustumPlanes);
    make_plane_from_points(&origin, &c, &d, gFrustumPlanes + 0x28);
    make_plane_from_points(&origin, &d, &a, gFrustumPlanes + 0x50);
    make_plane_from_points(&origin, &b, &c, gFrustumPlanes + 0x78);
}
