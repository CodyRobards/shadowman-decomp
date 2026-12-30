typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad0[0x28]; f32 bounce; u8 pad2C[7]; u8 flags; u8 pad34[0x1C]; } EffectType;
typedef struct { u8 pad0[8]; EffectType *types; } EffectBank;
typedef struct { u8 pad0[0x44]; s32 type; u8 pad48[8]; u8 flags; u8 pad51[3]; Vec3f pos; u8 pad60[0xC]; Vec3f vel; } Effect;
typedef struct { s32 unk0; s32 mesh; s32 face; Vec3f pos; u8 pad18[8]; f32 fraction; } Hit;
extern Vec3f gParticleVelBase;
extern f32 gFacePlaneY;
extern f32 gFacePlaneZ;
extern f32 gFacePlaneNegHorizLen;
extern f32 gFacePlaneX;
extern s32 gActiveModel;
extern s8 gEffectBounced;
extern EffectBank *gCurEffectClass;
extern Vec3f gEffectFrameTimes;
void play_effect_sound(Effect *, s32);
void setup_face_plane(s32);

/**
 * Handles an effect's collision with a level face. If the effect type does not bounce (flag 2 clear),
 * the effect stops at the hit point with zero velocity. Otherwise it advances to the hit fraction,
 * reflects its direction off the face plane set up by setup_face_plane, continues for the remaining
 * step with the type's bounce factor applied to the new velocity, plays hit sound 3 unless flag 4
 * suppresses it, and marks the effect as bounced for this frame.
 */
void resolve_effect_hit(Effect *effect, Hit *hit)
{
    Vec3f stepStart;
    Vec3f stepEnd;
    Vec3f moveDir;
    f32 stepX, stepY, stepZ;
    f32 stepLen, remainLen, travelLen, bounceFactor;
    f32 reflX, reflY, reflZ, sideComp, normalComp, crossComp;

    if (!(gCurEffectClass->types[effect->type].flags & 2)) {
        effect->pos = hit->pos;
        effect->vel = gParticleVelBase;
    }
    if (gCurEffectClass->types[effect->type].flags & 2) {
        stepEnd = effect->pos;
        stepStart = stepEnd;
        stepX = effect->vel.x * gEffectFrameTimes.y;
        stepY = effect->vel.y * gEffectFrameTimes.y;
        stepZ = effect->vel.z * gEffectFrameTimes.y;
        stepEnd.x += stepX; stepEnd.y += stepY; stepEnd.z += stepZ;
 stepLen = sqrtf(stepX * stepX + stepY * stepY + stepZ * stepZ);
        moveDir.x = effect->vel.x / stepLen;
        moveDir.y = effect->vel.y / stepLen;
        moveDir.z = effect->vel.z / stepLen;
        travelLen = hit->fraction * stepLen;
        effect->pos.x += moveDir.x * travelLen;
        effect->pos.y += moveDir.y * travelLen;
        effect->pos.z += moveDir.z * travelLen;
        bounceFactor = gCurEffectClass->types[effect->type].bounce;
        remainLen = stepLen - travelLen;
        gActiveModel = hit->mesh;
        setup_face_plane(hit->face);
        reflX = moveDir.x; reflY = moveDir.y; reflZ = moveDir.z;
 sideComp = reflX*gFacePlaneZ + reflZ*-gFacePlaneX;
 normalComp = reflY*gFacePlaneY + (reflX*gFacePlaneX + reflZ*gFacePlaneZ)*-gFacePlaneNegHorizLen;
 crossComp = reflY*gFacePlaneNegHorizLen + (reflX*gFacePlaneX + reflZ*gFacePlaneZ)*gFacePlaneY;
 normalComp = -normalComp;
 reflX = sideComp*gFacePlaneZ + (normalComp*-gFacePlaneNegHorizLen + crossComp*gFacePlaneY)*gFacePlaneX;
 reflY = normalComp*gFacePlaneY + crossComp*gFacePlaneNegHorizLen;
 reflZ = sideComp*-gFacePlaneX + (normalComp*-gFacePlaneNegHorizLen + crossComp*gFacePlaneY)*gFacePlaneZ;

        effect->pos.x += reflX * remainLen * bounceFactor;
        effect->pos.y += reflY * remainLen * bounceFactor;
        effect->pos.z += reflZ * remainLen * bounceFactor;
        effect->vel.x = reflX * stepLen * bounceFactor;
        effect->vel.y = reflY * stepLen * bounceFactor;
        effect->vel.z = reflZ * stepLen * bounceFactor;
        if (!(effect->flags & 4)) {
            play_effect_sound(effect, 3);
        }
        gEffectBounced = 1;
    }
}
