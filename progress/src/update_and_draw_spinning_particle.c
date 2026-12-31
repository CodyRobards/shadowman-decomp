typedef struct { f32 x, y, z; } Vec3f;
typedef struct { s16 x, y, z, flag, s, t; u32 color; } Vert;
typedef struct { u8 pad0[4]; u8 w; u8 h; u8 pad6[10]; } Frame;
typedef struct { u8 pad0[0x14]; f32 step; } Timer;
typedef struct {
    Vec3f pos; f32 mC; f32 m10; f32 m14; Vec3f vel; u8 pad24[8]; f32 angle; u8 pad30[8]; f32 spin; u8 pad3C[0x10];
    f32 size; f32 maxLife; f32 life; f32 frame; f32 rate; u8 pad60[0x12]; u8 flags;
} Particle;
f32 math_cos(f32);
f32 math_sin(f32);
Vert *alloc_vertices(s32);
void transform_and_queue_sprite(Vert *, s32, s32, Particle *);
Frame *acquire_object(s32);
extern Frame *gLoadedObject;
extern Timer gEffectState;
#define PACK(r, g, b, a) (((r) << 24) + ((g) << 16) + ((b) << 8) + (a))

/**
 * Step a spinning effect particle, then draw it as a rotating quad.
 *
 * Advances the particle by the effect clock timestep (position from
 * velocity, vertical drag, rotation by spin), grows its size from the
 * animation frame/lifetime ratio, and clamps the frame to maxLife - 1
 * (zeroing the remaining life) at the end of its life. If object 0x2D
 * loads, it builds a four-vertex quad rotated by the particle angle,
 * sized by that ratio, coloured by remaining life (white when flag
 * bit 1 is set, greyscale otherwise), UV-scaled to the current frame's
 * texel size, and queues it as a transformed sprite.
 */
void update_and_draw_spinning_particle(Particle *particle) {
    Vert *quadVertices;
    s32 frameIndex;
    f32 cosExtent, sinExtent;
    u32 alpha;
    u32 color;

    particle->pos.x += particle->vel.x * gEffectState.step;
    particle->pos.y += particle->vel.y * gEffectState.step;
    particle->pos.z += particle->vel.z * gEffectState.step;
    particle->vel.y *= 0.98f;
    particle->angle += particle->spin;
    particle->size = particle->frame / particle->maxLife * particle->mC + 6.5f;
    particle->frame += particle->rate * gEffectState.step;
    if (particle->frame > (s32) (particle->maxLife - 1.0f)) {
        particle->frame = (s32) (particle->maxLife - 1.0f);
        particle->life = 0.0f;
    }
    gLoadedObject = acquire_object(0x2D);
    if (gLoadedObject != NULL) {
        quadVertices = alloc_vertices(4);
        if (quadVertices != NULL) {
            frameIndex = particle->frame;
            cosExtent = particle->size * (math_cos(particle->angle * 0.017453294f) * 4.0f);
            sinExtent = particle->size * (math_sin(particle->angle * 0.017453294f) * 4.0f);
            quadVertices[0].z = 0;
            quadVertices[1].z = 0;
            quadVertices[2].z = 0;
            quadVertices[3].z = 0;
            quadVertices[0].x = cosExtent;
            quadVertices[1].y = -cosExtent;
            quadVertices[2].x = -cosExtent;
            quadVertices[3].y = cosExtent;
            quadVertices[0].y = sinExtent;
            quadVertices[1].x = sinExtent;
            quadVertices[2].y = -sinExtent;
            quadVertices[3].x = -sinExtent;
            alpha = particle->life / particle->maxLife * 255.0f;
            if (particle->flags & 2) {
                color = PACK(255, 255, 255, alpha & 0xFF);
            } else {
                alpha &= 0xFF;
                color = PACK(alpha, alpha, alpha, alpha);
            }
            quadVertices[0].flag = 0;
            quadVertices[0].s = gLoadedObject[frameIndex].w << 6;
            quadVertices[0].t = 0;
            quadVertices[0].color = color;
            quadVertices[1].flag = 0;
            quadVertices[1].s = gLoadedObject[frameIndex].w << 6;
            quadVertices[1].t = gLoadedObject[frameIndex].h << 6;
            quadVertices[1].color = color;
            quadVertices[2].flag = 0;
            quadVertices[2].s = 0;
            quadVertices[2].t = gLoadedObject[frameIndex].h << 6;
            quadVertices[2].color = color;
            quadVertices[3].flag = 0;
            quadVertices[3].t = 0;
            quadVertices[3].s = 0;
            quadVertices[3].color = color;
            transform_and_queue_sprite(quadVertices, frameIndex, (particle->flags & 2) ? 6 : 0x46, particle);
        }
    }
}
