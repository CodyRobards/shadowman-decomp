typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u32 color;
} Vtx802A12A8;
typedef struct {
    u8 pad0[4];
    u8 width;
    u8 height;
    u8 pad6[10];
} Tex802A12A8;
typedef struct {
    f32 x, y, z;
    f32 size;
    u8 pad10[8];
    f32 velX, velY, velZ;
    f32 rotX, rotY, rotZ;
    f32 spinX, spinY, spinZ;
    u8 pad3C[0x10];
    f32 scale;
    f32 duration;
    f32 life;
    f32 frame;
    f32 drag;
    u8 pad60[8];
    u8 r, g, b;
    u8 pad6B;
    s32 texture;
    u8 pad70[2];
    u8 flags;
    s8 state;
} Particle802A12A8;
typedef struct { u8 pad0[0x14]; f32 delta; } Clock802A12A8;

f32 math_cos(f32);
f32 math_sin(f32);
Vtx802A12A8 *alloc_vertices(s32);
void transform_and_queue_sprite(Vtx802A12A8 *, s32, s32, Particle802A12A8 *);
Tex802A12A8 *acquireObject(s32);
void apply_drag(Particle802A12A8 *, f32);
extern Tex802A12A8 *gLoadedObject;
extern Clock802A12A8 gEffectState;

/**
 * Advances one particle by one frame: it ages and clamps remaining life, integrates position and
 * velocity (including a constant drift unless flag 1 blocks it), applies rotation, spin decay and
 * drag, and resets scale from the life left. If the particle's texture is loaded and life remains, it
 * builds a rotating, fading 4-vertex sprite quad tinted with the particle's colour and queues it for
 * drawing.
 */
void update_effect_particle(Particle802A12A8 *particle)
{
    Vtx802A12A8 *verts;
    f32 x, y;
    u32 alpha;
    u32 frame;
    u32 color;
    u8 r, g, b;

    if (particle->state == 0) {
        if (particle->duration - 10.0f < particle->life) {
            particle->scale = (10.0f - (particle->life - (particle->duration - 10.0f))) * particle->size * 0.1f;
        } else {
            particle->scale = particle->size;
            particle->state++;
        }
    }
    particle->life -= gEffectState.delta;
    if (particle->life <= 0.0f) {
        particle->life = 0.0f;
    }
    particle->x += particle->velX * gEffectState.delta;
    particle->y += particle->velY * gEffectState.delta;
    particle->z += particle->velZ * gEffectState.delta;
    if (!(particle->flags & 1)) {
        particle->velY -= gEffectState.delta * -0.16f;
    }
    particle->rotX += particle->spinX * gEffectState.delta;
    particle->rotY += particle->spinY * gEffectState.delta;
    particle->rotZ += particle->spinZ * gEffectState.delta;
    particle->spinX *= 0.98f;
    apply_drag(particle, particle->drag);
    particle->scale = particle->size - particle->life / particle->duration * particle->size;
    gLoadedObject = acquireObject(particle->texture);
    if (gLoadedObject != NULL) {
        u32 fadeAlpha = particle->life / particle->duration * 130.0f;

        alpha = fadeAlpha;
        if (fadeAlpha != 0) {
            verts = alloc_vertices(4);
            if (verts != NULL) {
                x = particle->scale * (math_cos(particle->rotX * 0.017453294f) * 16.0f);
                y = particle->scale * (math_sin(particle->rotX * 0.017453294f) * 16.0f);
                verts[0].z = 0;
                verts[1].z = 0;
                verts[2].z = 0;
                verts[3].z = 0;
                verts[0].x = x;
                verts[0].y = y;
                verts[1].x = y;
                verts[1].y = -x;
                verts[2].x = -x;
                verts[2].y = -y;
                verts[3].x = -y;
                verts[3].y = x;
                r = particle->r;
                g = particle->g;
                b = particle->b;
                if (!(particle->flags & 2)) {
                    f32 fade = particle->life / particle->duration;

                    r = (s32)(r * fade);
                    g = (s32)(g * fade);
                    b = (s32)(b * fade);
                }
                frame = particle->frame;
                color = (r << 24) + (g << 16) + (b << 8) + (u8)*&alpha;
                verts[0].flag = 0;
                verts[0].s = gLoadedObject[frame].width << 6;
                verts[0].t = 0;
                verts[0].color = color;
                verts[1].flag = 0;
                verts[1].s = gLoadedObject[frame].width << 6;
                verts[1].t = gLoadedObject[frame].height << 6;
                verts[1].color = color;
                verts[2].flag = 0;
                verts[2].s = 0;
                verts[2].t = gLoadedObject[frame].height << 6;
                verts[2].color = color;
                verts[3].flag = 0;
                verts[3].t = 0;
                verts[3].s = 0;
                verts[3].color = color;
                transform_and_queue_sprite(verts, frame, 6, particle);
            }
        }
    }
}
