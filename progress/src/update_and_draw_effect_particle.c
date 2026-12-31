typedef struct { f32 x, y, z; } V3C8AC;
typedef struct { V3C8AC pos; V3C8AC vel; } PartC8AC;
typedef struct { u8 pad0[0x28]; u8 *verts; u8 pad2C[0xE]; u16 count; } ModelC8AC;
typedef struct {
    V3C8AC pos;
    u8 pad0C[0xC];
    V3C8AC vel;
    V3C8AC rot;
    u8 pad30[0x14];
    PartC8AC *part;
    u8 pad48[4];
    f32 scale;
    f32 maxTime;
    f32 time;
    s32 unk58;
    u8 pad5C[0x10];
    s32 index;
    u8 pad70[2];
    u8 flags;
} ObjC8AC;
typedef struct {
    u8 pad0[0x18];
    V3C8AC rot;
    V3C8AC pos;
    f32 scale;
    f32 m[4][3];
    ModelC8AC *model;
    s32 unk68;
    s32 unk6C;
    u8 alpha;
    u8 pad71[0xF];
    s32 tex;
    u8 pad84[0xC];
} DrawC8AC;
typedef struct { u8 pad0[8]; s32 tex; u8 padC[4]; } TexEntC8AC;

extern void project_and_draw_model(DrawC8AC *, s32);
extern void push_view_matrix(void *);
extern void pop_view_matrix(void *);
extern void multiply_3x4_matrices(void *, f32 (*)[3], void *);
extern void multiply_matrix(f32 (*)[3], f32 (*)[3], f32 (*)[3]);
extern void build_euler_matrix(V3C8AC *, f32 (*)[3]);
extern s32 acquire_object(s32);
extern ModelC8AC *get_model(s32, s32);
extern s32 gLoadedObject;
extern TexEntC8AC gModelTable[];
extern u8 *gView;
extern f32 gEffectState[];

/**
 * Steps and draws one effect particle: integrates its position (and its sub-particle's, with drag
 * applied to the sub-particle velocity when flag bit 0 is set), counts down its remaining life, then
 * draws its model. The model is placed by a matrix combining the particle rotation with the
 * sub-particle position as scale and the particle position as translation, and every vertex's alpha
 * bytes are set from the remaining-life fraction so the particle fades out. Nothing is drawn if the
 * model or its acquired texture is missing.
 */
void update_and_draw_effect_particle(ObjC8AC *particle) {
    DrawC8AC s;
    f32 sm[4][3];
    PartC8AC *part;
    ModelC8AC *model;
    u32 loopIndex;

    particle->pos.x += particle->vel.x * gEffectState[5];
    particle->pos.y += particle->vel.y * gEffectState[5];
    particle->pos.z += particle->vel.z * gEffectState[5];
    particle->time -= gEffectState[5];
    part = particle->part;
    if (particle->time <= 0.0f) {
        particle->time = 0.0f;
    }
    if (particle->flags & 1) {
        part->vel.x *= *(f32 *)0x215C50;
        part->vel.y *= *(f32 *)0x215C50;
        part->vel.z *= *(f32 *)0x215C50;
    }
    part->pos.x += part->vel.x * gEffectState[5];
    part->pos.y += part->vel.y * gEffectState[5];
    part->pos.z += part->vel.z * gEffectState[5];
    model = get_model(particle->index, particle->unk58);
    if (model != NULL) {
        s.tex = acquire_object(gModelTable[particle->index].tex);
        if (s.tex != 0) {
            f32 a;
            f32 lim;
            u32 t;
            u8 *v;
            s32 *p;
            u32 n;

            s.pos = particle->pos;
            s.model = model;
            s.rot.x = s.rot.y = s.rot.z = 0.0f;
            s.unk68 = s.unk6C = 0;
            s.scale = particle->scale;
            a = (particle->time / particle->maxTime) * *(f32 *)0x215C54;
            lim = *(f32 *)0x215C58;
            if (!(lim <= a)) {
                t = (s32)a;
            } else {
                t = (s32)(a - lim) | 0x80000000;
            }
            s.alpha = t;
            build_euler_matrix(&particle->rot, s.m);
            for (loopIndex = 0, p = (s32 *)sm; loopIndex < 12; loopIndex++) {
                *p++ = 0;
            }
            sm[0][0] = part->pos.x;
            sm[1][1] = part->pos.y;
            sm[2][2] = part->pos.z;
            multiply_matrix(s.m, sm, s.m);
            s.m[3][0] = particle->pos.x;
            s.m[3][1] = particle->pos.y;
            s.m[3][2] = particle->pos.z;
            push_view_matrix(gView + 0x3C);
            multiply_3x4_matrices(gView + 0x3C, s.m, gView + 0x3C);
            n = model->count;
            v = model->verts;
            for (loopIndex = 0; loopIndex < n; loopIndex++) {
                v[4] = v[5] = v[6] = v[7] = s.alpha;
                v += 8;
            }
            gLoadedObject = s.tex;
            project_and_draw_model(&s, 1);
            pop_view_matrix(gView + 0x3C);
        }
    }
}

