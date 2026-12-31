f32 math_cos(f32);
f32 math_sin(f32);
EffectVertex *alloc_vertices(s32);
void transform_and_queue_sprite(void *, s32, s32, void *);
s32 get_particle_frame_count(s32);
EffectFrame *acquire_object(s32);
extern EffectFrame *gLoadedObject;
extern EffectClock gEffectState;

/* Effect particle record drawn as a spinning quad (offsets as in
 * EffectParticle, with +0x5C used here as the frame advance rate). */
typedef struct {
    EffectVec pos;
    u8 pad0C[0xC];
    EffectVec vel;
    u8 pad24[8];
    f32 rotZ;
    u8 pad30[0x1C];
    f32 scale;
    f32 duration;
    f32 life;
    f32 frame;
    f32 frameRate;
    u8 pad60[0xC];
    s32 texture;
} SpinningParticle;

/* Float constants in the overlay's data (ROM 0x2159A8..0x2159B4). */
#define PARTICLE_SPIN_FACTOR (*(f32 *)0x2159A8)
#define PARTICLE_ALPHA_SCALE (*(f32 *)0x2159AC)
#define FLOAT_TO_U32_BIAS (*(f32 *)0x2159B0)
#define DEGREES_TO_RADIANS (*(f32 *)0x2159B4)

/**
 * Advances one spinning effect particle by the frame delta and draws it
 * as a rotating textured quad. The rotation angle (+0x2C) advances by
 * delta times a constant, the position integrates its velocity, life
 * counts down (clamped at zero), and the animation frame advances by
 * frameRate * delta, wrapping modulo the texture object's frame count
 * (from get_particle_frame_count) when past the last frame. If the texture object
 * loads and the fade alpha (life/duration scaled, converted to a byte)
 * is nonzero, it allocates four vertices forming a square of the
 * particle's scale rotated by cos/sin of the angle, with UVs sized by
 * the current frame's texel width/height, a grey colour packed from the
 * alpha byte, and queues the quad via transform_and_queue_sprite with
 * mode 0x46. The alpha conversion keeps the target's explicit
 * bias-and-sign-bit spelling, which is what makes the byte match.
 */
void draw_rotating_particle_quad(SpinningParticle *particle)
{
    f32 radFactor;
    f32 cosComponent;
    f32 lifeLeft;
    f32 alphaFloat;
    f32 sinValue;
    f32 alphaBias;
    f32 sinComponent;
    s32 cosInt;
    s32 negCosInt;
    s32 sinInt;
    s32 negSinInt;
    s32 frameIndex;
    s32 frameCountMinus1;
    u8 alpha;
    EffectFrame *acquiredObject;
    EffectVertex *verts;

    particle->rotZ = particle->rotZ + (gEffectState.delta * PARTICLE_SPIN_FACTOR);
    particle->pos.x = particle->pos.x + (particle->vel.x * gEffectState.delta);
    particle->pos.y = particle->pos.y + (particle->vel.y * gEffectState.delta);
    particle->pos.z = particle->pos.z + (particle->vel.z * gEffectState.delta);
    lifeLeft = particle->life - gEffectState.delta;
    particle->life = lifeLeft;
    if (lifeLeft <= 0.0f)
    {
        particle->life = 0.0f;
    }
    frameCountMinus1 = get_particle_frame_count(particle->texture) - 1;
    alphaBias = particle->frame + (particle->frameRate * gEffectState.delta);
    particle->frame = alphaBias;
    if ((frameCountMinus1 != 0) && ((f32)frameCountMinus1 < alphaBias))
    {
        particle->frame = (f32)((s32)alphaBias % frameCountMinus1);
    }
    acquiredObject = acquire_object(particle->texture);
    gLoadedObject = acquiredObject;
    if (acquiredObject != NULL)
    {
        alphaFloat = (particle->life / particle->duration) * PARTICLE_ALPHA_SCALE;
        alphaBias = FLOAT_TO_U32_BIAS;
        {
            u32 alphaWord;
            if (!(alphaBias <= alphaFloat))
            {
                alphaWord = (s32)alphaFloat;
            }
            else
            {
                alphaWord = (s32)(alphaFloat - alphaBias); alphaWord = alphaWord | 0x80000000;
            }
            alpha = alphaWord;
        }
        if (alpha != 0)
        {
            verts = alloc_vertices(4);
            if (verts != NULL)
            {
                f32 sine;
                f32 angle = particle->rotZ;
                f32 scale;
                radFactor = DEGREES_TO_RADIANS;
                sine = math_cos(angle * radFactor);
                angle = particle->rotZ * radFactor;
                cosComponent = particle->scale * sine;
                sinValue = math_sin(angle);
                scale = particle->scale;
                verts[0].z = 0;
                verts[1].z = 0;
                verts[2].z = 0;
                verts[3].z = 0;
                cosInt = (s32)cosComponent;
                negCosInt = (s32)(-cosComponent);
                sinComponent = scale * sinValue;
                verts[0].x = (s16)cosInt;
                verts[1].y = (s16)negCosInt;
                verts[2].x = (s16)negCosInt;
                verts[3].y = (s16)cosInt;
                sinInt = (s32)sinComponent;
                verts[0].y = (s16)sinInt;
                verts[1].x = (s16)sinInt;
                negSinInt = (s32)(-sinComponent);
                verts[2].y = (s16)negSinInt;
                verts[3].x = (s16)negSinInt;
                frameIndex = (s32)particle->frame;
                verts[0].flag = 0;
                verts[0].s = (s16)(gLoadedObject[frameIndex].width << 6);
                verts[0].t = 0;
                verts[0].color = ((u32)alpha << 24) + ((u32)alpha << 16) + ((u32)alpha << 8) + (u32)alpha;
                verts[1].flag = 0;
                verts[1].s = (s16)(gLoadedObject[frameIndex].width << 6);
                verts[1].t = (s16)(gLoadedObject[frameIndex].height << 6);
                verts[1].color = ((u32)alpha << 24) + ((u32)alpha << 16) + ((u32)alpha << 8) + (u32)alpha;
                verts[2].flag = 0;
                verts[2].s = 0;
                verts[2].t = (s16)(gLoadedObject[frameIndex].height << 6);
                verts[2].color = ((u32)alpha << 24) + ((u32)alpha << 16) + ((u32)alpha << 8) + (u32)alpha;
                verts[3].flag = 0;
                verts[3].t = 0;
                verts[3].s = 0;
                verts[3].color = ((u32)alpha << 24) + ((u32)alpha << 16) + ((u32)alpha << 8) + (u32)alpha;
                transform_and_queue_sprite(verts, frameIndex, 0x46, particle);
            }
        }
    }
}
