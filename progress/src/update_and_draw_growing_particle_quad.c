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

Tex *acquire_object(s32);
Vtx *alloc_vertices(s32);
void build_euler_matrix(void *, f32 (*)[3]);
void queue_primitive(Vtx *, s32, s32, s32, s32, void *);

/**
 * Steps an effect particle (position by velocity over the effect timestep, size grown by a fixed
 * per-frame amount, animation frame advanced and clamped to frames-1, which also zeroes its life
 * field), then draws it as a square quad in the particle's euler orientation: the four (+/-size, 0,
 * +/-size) corners are rotated by build_euler_matrix, translated by the particle position relative to
 * the view origin, given full-frame UVs and a fixed colour, and queued for frame (s32)frame.
 */
void update_and_draw_growing_particle_quad(Arg0 *particle) {
    Vec3 corners[4];
    Vec3 rotatedCorner;
    f32 m[4][3];
    Vtx *vertices;
    Vec3 *viewOrigin;
    u32 corner;
    f32 lastFrame;
    u32 frameIndex;

    particle->pos.x += particle->vel.x * gEffectState.dt;
    particle->pos.y += particle->vel.y * gEffectState.dt;
    particle->pos.z += particle->vel.z * gEffectState.dt;
    particle->size += *(f32 *)0x215A8C;
    particle->frame += particle->frameSpeed * gEffectState.dt;
    lastFrame = (s32)particle->frames - 1;
    if (lastFrame < particle->frame) {
        particle->frame = lastFrame;
        particle->f54 = 0;
    }
    gLoadedObject = acquire_object(particle->texId);
    if (gLoadedObject == NULL) {
        return;
    }
    vertices = alloc_vertices(4);
    if (vertices == NULL) {
        return;
    }
    build_euler_matrix(particle->rot, m);
    corners[0].z = corners[1].z = -particle->size;
    corners[2].z = corners[3].z = particle->size;
    corners[0].x = corners[3].x = -particle->size;
    corners[1].x = corners[2].x = particle->size;
    viewOrigin = gView;
    for (corner = 0; corner < 4; corner++) {
        rotatedCorner.x = corners[corner].x * m[0][0] + corners[corner].z * m[0][2] + particle->pos.x;
        rotatedCorner.y = corners[corner].x * m[1][0] + corners[corner].z * m[1][2] + particle->pos.y;
        rotatedCorner.z = corners[corner].x * m[2][0] + corners[corner].z * m[2][2] + particle->pos.z;
        vertices[corner].ob[0] = rotatedCorner.x - viewOrigin->x;
        vertices[corner].ob[1] = rotatedCorner.y - viewOrigin->y;
        vertices[corner].ob[2] = rotatedCorner.z - viewOrigin->z;
    }
    vertices[0].flag = 0;
    vertices[0].tc[1] = 0;
    vertices[0].tc[0] = 0;
    vertices[0].color = -0x80;
    vertices[1].flag = 0;
    vertices[1].tc[0] = gLoadedObject->w << 6;
    vertices[1].tc[1] = 0;
    vertices[1].color = -0x80;
    vertices[2].flag = 0;
    vertices[2].tc[0] = gLoadedObject->w << 6;
    vertices[2].tc[1] = gLoadedObject->h << 6;
    vertices[2].color = -0x80;
    vertices[3].flag = 0;
    vertices[3].tc[0] = 0;
    vertices[3].tc[1] = gLoadedObject->h << 6;
    vertices[3].color = -0x80;
    if (!(*(f32 *)0x215A90 <= particle->frame)) {
        frameIndex = (s32)particle->frame;
    } else {
        frameIndex = (s32)(particle->frame - *(f32 *)0x215A90) | 0x80000000;
    }
    if (gLoadedObject != NULL) {
        queue_primitive(vertices, 0, 0, 4, 0, (u8 *)gLoadedObject + frameIndex * 16);
    }
}
