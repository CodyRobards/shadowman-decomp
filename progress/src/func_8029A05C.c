typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    s32 color;
} Vtx;

typedef struct {
    Vec3 pos;
    u8 pad0C[0x0C];
    Vec3 vel;
    u8 rot[0x28];
    f32 size;
    f32 frames;
    s32 f54;
    f32 frame;
    f32 frameSpeed;
    u8 pad60[0x0C];
    s32 texId;
} Arg0;

typedef struct {
    u8 pad00[0x14];
    f32 dt;
} D_8007DB78_t;

typedef struct {
    u8 pad00[0x34];
    u8 w;
    u8 h;
} Tex;

extern D_8007DB78_t gEffectState;
extern Tex *gLoadedObject;
extern Vec3 *gView;

Tex *acquireObject(s32);
Vtx *alloc_vertices(s32);
void build_euler_matrix(void *, f32 (*)[3]);
void queue_primitive(Vtx *, s32, s32, s32, s32, void *);

void func_8029A05C(Arg0 *arg0) {
    Vec3 rows[4];
    Vec3 tmp;
    f32 m[4][3];
    Vtx *v;
    Vec3 *org;
    u32 i;
    f32 t;
    u32 idx;

    arg0->pos.x += arg0->vel.x * gEffectState.dt;
    arg0->pos.y += arg0->vel.y * gEffectState.dt;
    arg0->pos.z += arg0->vel.z * gEffectState.dt;
    arg0->size += *(f32 *)0x215A8C;
    arg0->frame += arg0->frameSpeed * gEffectState.dt;
    t = (s32)arg0->frames - 1;
    if (t < arg0->frame) {
        arg0->frame = t;
        arg0->f54 = 0;
    }
    gLoadedObject = acquireObject(arg0->texId);
    if (gLoadedObject == NULL) {
        return;
    }
    v = alloc_vertices(4);
    if (v == NULL) {
        return;
    }
    build_euler_matrix(arg0->rot, m);
    rows[0].z = rows[1].z = -arg0->size;
    rows[2].z = rows[3].z = arg0->size;
    rows[0].x = rows[3].x = -arg0->size;
    rows[1].x = rows[2].x = arg0->size;
    org = gView;
    for (i = 0; i < 4; i++) {
        tmp.x = rows[i].x * m[0][0] + rows[i].z * m[0][2] + arg0->pos.x;
        tmp.y = rows[i].x * m[1][0] + rows[i].z * m[1][2] + arg0->pos.y;
        tmp.z = rows[i].x * m[2][0] + rows[i].z * m[2][2] + arg0->pos.z;
        v[i].ob[0] = tmp.x - org->x;
        v[i].ob[1] = tmp.y - org->y;
        v[i].ob[2] = tmp.z - org->z;
    }
    v[0].flag = 0;
    v[0].tc[1] = 0;
    v[0].tc[0] = 0;
    v[0].color = -0x80;
    v[1].flag = 0;
    v[1].tc[0] = gLoadedObject->w << 6;
    v[1].tc[1] = 0;
    v[1].color = -0x80;
    v[2].flag = 0;
    v[2].tc[0] = gLoadedObject->w << 6;
    v[2].tc[1] = gLoadedObject->h << 6;
    v[2].color = -0x80;
    v[3].flag = 0;
    v[3].tc[0] = 0;
    v[3].tc[1] = gLoadedObject->h << 6;
    v[3].color = -0x80;
    if (!(*(f32 *)0x215A90 <= arg0->frame)) {
        idx = (s32)arg0->frame;
    } else {
        idx = (s32)(arg0->frame - *(f32 *)0x215A90) | 0x80000000;
    }
    if (gLoadedObject != NULL) {
        queue_primitive(v, 0, 0, 4, 0, (u8 *)gLoadedObject + idx * 16);
    }
}
