typedef struct { f32 x, y, z; } Vec3F;
typedef struct { s16 x, y, z, flag, s, t; s32 color; } QuadVertex;
typedef struct { u8 pad0[4]; u8 w; u8 h; } QuadTexture;
typedef struct { u8 pad0[0xD8]; f32 y; Vec3F *dir; } ActorStateQuad;
f32 func_8011B7E0(f32, f32);
QuadVertex *alloc_vertices(s32);
void queue_primitive(QuadVertex *, s32, s32, u8, u8, QuadTexture *);
void build_euler_matrix(Vec3F *, f32 (*)[3]);
QuadTexture *acquire_object(s32);
extern QuadTexture *gLoadedObject;
extern Vec3F *gView;
extern Vec3F *gBody;

/**
 * Draws the textured quad that follows the actor model (the caller,
 * update_and_draw_actor_entry, calls this with the actor state right after drawing
 * the model when the state's direction pointer is set). The quad is
 * centred at the body position with the state's y, shifted backwards
 * along the direction, sized by the ROM constant at 0x215DE8, and
 * oriented to face the direction; its vertices are made relative to
 * the view point and it is queued with texture object 0x1A.
 */
void draw_oriented_actor_quad(ActorStateQuad *state) {
    Vec3F pos;
    Vec3F out;
    f32 m[4][3];
    Vec3F ang;
    Vec3F c[4];
    Vec3F *dir;
    QuadVertex *v;
    f32 size;
    s32 i;

    pos.x = gBody->x;
    pos.z = gBody->z;
    if (state != NULL) {
        dir = state->dir;
        if (dir != NULL) {
            v = alloc_vertices(4);
            if (v != NULL) {
                pos.y = state->y;
                gLoadedObject = acquire_object(0x1A);
                if (gLoadedObject != NULL) {
                    ang.x = func_8011B7E0(__builtin_sqrtf(dir->x * dir->x + dir->z * dir->z), -dir->y);
                    ang.y = func_8011B7E0(-dir->x, -dir->z);
                    ang.z = 0.0f;
                    build_euler_matrix(&ang, m);
                    size = *(f32 *)0x215DE8;
                    c[0].x = -size;
                    c[0].z = -size;
                    c[1].x = size;
                    c[1].z = -size;
                    c[2].x = size;
                    c[2].z = size;
                    c[3].x = -size;
                    c[3].z = size;
                    pos.x -= dir->x * *(f32 *)0x215DEC;
                    pos.y -= dir->y * *(f32 *)0x215DEC;
                    pos.z -= dir->z * *(f32 *)0x215DEC;
                    for (i = 0; i < 4; i++) {
                        out.x = c[i].x * m[0][0] + c[i].z * m[0][2] + pos.x;
                        out.y = c[i].x * m[1][0] + c[i].z * m[1][2] + pos.y;
                        out.z = c[i].x * m[2][0] + c[i].z * m[2][2] + pos.z;
                        v[i].x = out.x - gView->x;
                        v[i].y = out.y - gView->y;
                        v[i].z = out.z - gView->z;
                    }
                    v[0].flag = 0;
                    v[0].t = 0;
                    v[0].s = 0;
                    v[0].color = -0x80;
                    v[1].flag = 0;
                    v[1].s = gLoadedObject->w << 6;
                    v[1].t = 0;
                    v[1].color = -0x80;
                    v[2].flag = 0;
                    v[2].s = gLoadedObject->w << 6;
                    v[2].t = gLoadedObject->h << 6;
                    v[2].color = -0x80;
                    v[3].flag = 0;
                    v[3].s = 0;
                    v[3].t = gLoadedObject->h << 6;
                    v[3].color = -0x80;
                    if (gLoadedObject != NULL) {
                        queue_primitive(v, 0, 0, 4, 0, gLoadedObject);
                    }
                }
            }
        }
    }
}
