/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 distance_between_points(EffectVec *, EffectVec *);
extern EffectVec gCameraPos;
extern s32 gLevelGaugePart1NearCount;

/**
 * Counts this entry's actor toward level gauge part 1 when the actor is
 * near the camera: if the distance from gCameraPos to the actor node's
 * position (+0x24, reached through the entry at +8) is below the ROM
 * threshold float at 0x2031A0, gLevelGaugePart1NearCount is incremented.
 */
void count_gauge_part1_if_actor_near_camera(ActorPositionCaptureEntry *entry) {
    if (distance_between_points(&gCameraPos, &entry->actor->position) < *(f32 *)0x2031A0) {
        gLevelGaugePart1NearCount += 1;
    }
}
