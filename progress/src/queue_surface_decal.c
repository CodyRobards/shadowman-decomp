typedef struct {
    f32 x, y, z;
} ProjectVec;

typedef struct {
    f32 m[3][3];
    ProjectVec origin;
} ProjectTransform;

typedef struct {
    ProjectVec origin;
    u8 pad0C[0x30];
    ProjectTransform view;
} ProjectCamera;

typedef struct {
    s16 x, y, z, flag;
    s16 s, t;
    u32 rgba;
} ProjectVertex;

typedef struct {
    u32 header;
    u8 width, height;
} ProjectTexture;

typedef struct {
    ProjectVec direction;
    u32 flags;
} ProjectNormal;

typedef struct {
    u8 pad00[0x1C];
    ProjectNormal *normals;
} ProjectCollision;

typedef struct {
    u8 pad00[8];
    u16 normal;
} ProjectHit;

typedef struct {
    u8 pad00[0x34];
    f32 matrix[9];
} ProjectFrame;

typedef struct {
    u8 pad00[8];
    ProjectFrame *frame;
    u8 pad0C[0xC];
    u32 flags;
} ProjectLink;

typedef struct {
    u8 pad00[0x78];
    s32 type;
    u8 pad7C[4];
    ProjectVec origin;
    ProjectCollision *collision;
    ProjectHit *hit;
    u8 pad94[4];
    ProjectLink *link;
} ProjectResult;

typedef struct {
    ProjectVec start, end, center;
    ProjectVec unused;
    ProjectVec angles;
    u32 pad54;
    ProjectVec corners[4];
    ProjectVec projected;
    u32 pad94;
    f32 rotation[9];
    ProjectVec tail;
} ProjectScratch;

extern ProjectTexture *loadedObject;
extern s32 gObjectList, gTraceMode;
extern ProjectCamera *gView;
extern ProjectResult gSweepState;
extern s8 D_800755D9;

f32 func_8011B7E0(f32, f32);
ProjectVertex *alloc_vertices(s32);
void queue_primitive(ProjectVertex *, s32, s32, u8, u8, ProjectTexture *);
void multiply_matrix(f32 *, f32 *, f32 *);
f32 trace_collision(ProjectVec *, ProjectVec *, f32);
void build_euler_matrix(ProjectVec *, f32 *);
ProjectTexture *acquireObject(s32);
s32 set_active_model(s32, s8, s32);

static inline s32 project_transform(ProjectVec *out, const ProjectVec *in,
                                     const ProjectTransform *xf)
{
    f32 x, y, z, xx, xy, ox, oy, oz;
    s32 clip;
    x = in->x;
    xx = x * xf->m[0][0];
    y = in->y;
    xy = y * xf->m[0][1];
    z = in->z;
    oy = x * xf->m[1][0] + y * xf->m[1][1] + z * xf->m[1][2] + xf->origin.y;
    ox = xx + xy + z * xf->m[0][2] + xf->origin.x;
    out->y = oy;
    oz = x * xf->m[2][0] + y * xf->m[2][1] + z * xf->m[2][2] + xf->origin.z;
    clip = 0;
    out->x = ox;
    out->z = oz;
    if ((oz) < (ox)) clip = 1;
    if ((oz) < (oy)) clip |= 8;
    if ((ox) < (-(oz))) clip |= 2;
    if ((oy) < (-(oz))) clip |= 4;
    return clip;
}

/**
 * Ray-traces straight down from `point` and queues a textured quad lying on the surface it hits: the
 * flat mark the game drops under actors and under the camera. The hit's surface normal (combined with
 * the struck object's link frame when its flags allow) orients a halfWidth x halfHeight rectangle that
 * shrinks with the height of `point` above the surface; the four corners are projected to screen space
 * and queued as one primitive with texture 0x1A, white at half alpha, with the orientation angles
 * coming from the ROM's two-argument atan2 helper (whose symbol is named `sqrtf`, called here as
 * func_801
 */
void queue_surface_decal(ProjectVec *point, f32 distance, f32 halfWidth, f32 halfHeight, s32 traceMode)
{
    ProjectTexture *texture;
    ProjectScratch scratch;
    ProjectResult *result;
    ProjectNormal *normal;
    ProjectVertex *vertices;
    ProjectVertex *out;
    ProjectVec *corner;
    f32 w;
    f32 h;
    f32 scale;
    f32 hit;
    f64 depth;
    s32 clip;
    s32 i;
    s32 offscreen;

    clip = project_transform(&scratch.start, point, &gView->view);
    offscreen = clip & ~8;
    if (offscreen) return;

    scratch.end = *point;
    scratch.start = scratch.end;
    scratch.end.y -= distance;
    if (!set_active_model(gObjectList, D_800755D9, 0)) return;

    gTraceMode = traceMode;
    hit = trace_collision(&scratch.start, &scratch.end, 1.0f);
    loadedObject = acquireObject(0x1A);
    if (!loadedObject) return;

    result = &gSweepState;
    if (result->type != 1) return;
    normal = result->collision->normals + result->hit->normal;
    if (!normal) return;
    vertices = alloc_vertices(4);
    if (!vertices) return;

    depth = __builtin_fabs((f64)hit) * *(f64 *)0x215DF0;
    scratch.center.x = result->origin.x;
    scratch.center.y = result->origin.y;
    scratch.center.z = result->origin.z;
    scale = *(f64 *)0x215DF8 - depth;
    scratch.angles.x = func_8011B7E0(__builtin_sqrtf((normal->direction.x) * (normal->direction.x) + (normal->direction.z) * (normal->direction.z)), (-normal->direction.y));
    scratch.angles.y = func_8011B7E0(-normal->direction.x, -normal->direction.z);
    scratch.angles.z = 0;
    build_euler_matrix(&scratch.angles, scratch.rotation);
    if (result->link && (result->link->flags & 2)) {
        multiply_matrix(scratch.rotation, result->link->frame->matrix, scratch.rotation);
    }

    { w = halfWidth * scale; }
    { { h = halfHeight * scale; } }
    scratch.corners[0].x = -w;
    scratch.corners[0].z = -h;
    scratch.corners[1].x = w;
    scratch.corners[1].z = -h;
    scratch.corners[2].x = w;
    scratch.corners[2].z = h;
    scratch.corners[3].x = -w;
    scratch.corners[3].z = h;

    scratch.center.x -= normal->direction.x * (*(f32 *)0x215E00);
    scratch.center.y -= normal->direction.y * (*(f32 *)0x215E00);
    scratch.center.z -= normal->direction.z * (*(f32 *)0x215E00);

    corner = scratch.corners;
    i = 0;
    for (; i < 4; i++) {
        scratch.projected.x = corner[i].x * scratch.rotation[0] + corner[i].z * scratch.rotation[2] + scratch.center.x;
        scratch.projected.y = corner[i].x * scratch.rotation[3] + corner[i].z * scratch.rotation[5] + scratch.center.y;
        scratch.projected.z = corner[i].x * scratch.rotation[6] + corner[i].z * scratch.rotation[8] + scratch.center.z;
        vertices[i].x = (s32)(scratch.projected.x - gView->origin.x);
        vertices[i].y = (s32)(scratch.projected.y - gView->origin.y);
        vertices[i].z = (s32)(scratch.projected.z - gView->origin.z);
    }

    {
        s32 texCoord;
        texture = loadedObject;
        vertices[0].flag = 0;
        vertices[0].t = 0;
        vertices[0].s = 0;
        vertices[0].rgba = -0x80;
        vertices[1].flag = 0;
        texCoord = texture->width;
        vertices[1].t = 0;
        vertices[1].rgba = -0x80;
        vertices[2].flag = 0;
        vertices[1].s = texCoord << 6;
        vertices[2].s = texture->width << 6;
        texCoord = texture->height;
        vertices[2].rgba = -0x80;
        vertices[3].flag = 0;
        vertices[3].s = 0;
        vertices[2].t = texCoord << 6;
        texCoord = texture->height;
        vertices[3].rgba = -0x80;
        vertices[3].t = texCoord << 6;
    }
    if (texture) {
        queue_primitive(vertices, 0, 0, 4, 0, texture);
    }
}

