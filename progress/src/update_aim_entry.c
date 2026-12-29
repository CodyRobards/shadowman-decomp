/* A 3-float vector: aim angles (x pitch, y yaw, z roll), a direction or a position. */
typedef struct { f32 x, y, z; } Vec3;

/* One aim entry: the pitch/yaw angles it holds (0x20) and the weight the aim
 * eases toward a target value, or toward zero when the aim is released (0x2C). */
typedef struct { u8 pad0[0x20]; Vec3 angles; f32 weight; } AimEntry;

/* Aim state: flags at 0x1C (bit 0x100 = ignore the target and follow the
 * fallback direction) and the entry array pointer at 0x44. */
typedef struct { u8 pad0[0x1C]; u16 flags; u8 pad1E[0x26]; AimEntry *entries; } AimState;
extern s32 gFrameTicks;
extern s32 gUnderwater;
f32 fabsf(f32);
void setMem(Vec3 *, s32, s32);
/* The ROM symbol sqrtf is this game's two-float atan2-style helper, not a scalar
 * sqrt; on PC the port supplies it under the standard atan2f name. */
#ifdef PORT
f32 atan2f(f32, f32);
#define sqrtf atan2f
#else
f32 sqrtf(f32, f32);
#endif

/**
 * Updates one aim entry of an aim state each frame. In release mode (mode 0) it
 * eases the entry's weight toward zero and, once it is negligible, clears the
 * entry's angles; in aim mode it points the entry at the fallback direction (when
 * there is no target or flag 0x100 forces it, lowering the pitch underwater) or
 * at the target seen from the origin, wrapping the yaw into range and easing the
 * weight toward that mode's target value. The easing runs once per tick in
 * gFrameTicks, so the speed does not depend on the frame rate.
 */
void update_aim_entry(s32 index, s32 mode, AimState *state, Vec3 *target, Vec3 *fallback, Vec3 *origin, f32 yawOffset) {
    Vec3 angles;
    Vec3 diff;
    f32 len;
    f32 scale;
    s32 i;
    f32 yawAdj;
    yawAdj = yawOffset;
    setMem(&angles, 0, 0xC);
    if (mode == 0) {
        if (state->entries[index].weight != 0.0f) {
            for (i = 0; i < gFrameTicks; i++) {
                state->entries[index].weight = state->entries[index].weight - state->entries[index].weight * *(f32 *)0x218030;
            }
            if (fabsf(state->entries[index].weight) < *(f32 *)0x218034) {
                state->entries[index].weight = 0.0f;
                state->entries[index].angles.x = 0.0f;
                state->entries[index].angles.y = 0.0f;
                state->entries[index].angles.z = 0.0f;
            }
        }
    } else {
        if ((target == NULL) || ((state->flags & 0x100) != 0)) {
            angles.y = fallback->y;
            if (((state->flags & 0x100) != 0) && (gUnderwater != 0)) {
                angles.x = fallback->x - *(f32 *)0x218038;
            } else {
                angles.x = fallback->x;
            }
            if (angles.y < *(f32 *)0x21803C) {
                angles.y += *(f32 *)0x218040;
            }
            if (angles.y > *(f32 *)0x218044) {
                angles.y -= *(f32 *)0x218048;
            }
            for (i = 0; i < gFrameTicks; i++) {
                state->entries[index].weight = state->entries[index].weight + (*(f32 *)0x21804C - state->entries[index].weight) * *(f32 *)0x218050;
            }
        } else {
            diff.x = target->x - origin->x;
            diff.y = target->y - origin->y;
            diff.z = target->z - origin->z;
            len = __builtin_sqrtf(diff.x * diff.x + diff.z * diff.z);
            if (len == 0.0f) {
                return;
            }
            scale = *(f32 *)0x218054;
            angles.x = sqrtf(-diff.y, len) * scale;
            if (diff.z != 0.0f) {
                angles.y = sqrtf(diff.x, diff.z) * scale;
            } else {
                angles.y = ((diff.x * *(f32 *)0x218058) / fabsf(diff.x)) * scale;
            }
            if (angles.y < *(f32 *)0x21805C) {
                angles.y += *(f32 *)0x218060;
            }
            if (angles.y > *(f32 *)0x218064) {
                angles.y -= *(f32 *)0x218068;
            }
            for (i = 0; i < gFrameTicks; i++) {
                state->entries[index].weight = state->entries[index].weight + (*(f32 *)0x21806C - state->entries[index].weight) * *(f32 *)0x218070;
            }
        }
        state->entries[index].angles = angles;
        state->entries[index].angles.y += yawAdj;
    }
}
