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

M2C_UNK set_actor_state(s32);
f32 get_actor_yaw_difference(void);
s32 get_actor_weapon_stat_tenths();
M2C_UNK actor_enter_state_3();
M2C_UNK commit_actor_attack(s32);
extern M2C_UNK gCamera;
extern void *gActor;
extern M2C_UNK gAimYawLimits;
extern f32 gAimYawFarLimit;

/**
 * Decides whether the actor can start attack attackId now: requires the yaw difference to the target
 * inside gAimYawLimits..gAimYawFarLimit. On the 0x800000-flag path (byte 0x4C clear) it copies the
 * camera position into the actor target fields and either set_actor_state(attackId) or commits attack
 * 5; otherwise it requires actor+0x80 < rangeDist^2 and a nonzero weapon stat, then commits the
 * attack. Returns 1 if an attack was started. M2C_FIELD offsets are the actor struct fields.
 */
s32 actor_try_start_attack(s32 attackId, f32 rangeDist) {
    M2C_UNK *cameraA;
    f32 yawDiff;
    f32 yawDiff2;

    if (M2C_FIELD(gActor, s16 *, 0x20) == -1) {
        if ((M2C_FIELD(gActor, s32 *, 0x44) & 0x800000) && (M2C_FIELD(gActor, s8 *, 0x4C) == 0)) {
            M2C_UNK *cameraB;
            cameraB = &gCamera;
            M2C_FIELD(gActor, f32 *, 0x70) = (f32) M2C_FIELD(cameraB, f32 *, 0x24);
            M2C_FIELD(gActor, f32 *, 0x74) = (f32) M2C_FIELD(cameraB, f32 *, 0x28);
            M2C_FIELD(gActor, f32 *, 0x78) = (f32) M2C_FIELD(cameraB, f32 *, 0x2C);
            yawDiff = get_actor_yaw_difference();
            if (M2C_FIELD(&gAimYawLimits, f32 *, 4) < yawDiff) {
                if (yawDiff < gAimYawFarLimit) {
                    if (!(M2C_FIELD(gActor, s32 *, 0x48) & 0x1000)) {
                        M2C_FIELD(gActor, s8 *, 0x3C) = 4;
                    }
                    set_actor_state(attackId & 0xFF);
                    return 1;
                }
                goto block_9;
            }
block_9:
            if (!(M2C_FIELD(gActor, s32 *, 0x48) & 0x1000)) {
                M2C_FIELD(gActor, s8 *, 0x3C) = 4;
            }
            M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) | 0x40);
            commit_actor_attack(5);
            return 0;
        }
        yawDiff2 = get_actor_yaw_difference();
        if ((M2C_FIELD(&gAimYawLimits, f32 *, 4) < yawDiff2) && (yawDiff2 < gAimYawFarLimit)) {
            if (M2C_FIELD(gActor, f32 *, 0x80) < (rangeDist * rangeDist)) {
                if (!(get_actor_weapon_stat_tenths() & 0xFFFF)) {
                    actor_enter_state_3();
                    return 0;
                }
                M2C_FIELD(gActor, s32 *, 0x10) = 0;
                {
                    M2C_UNK *cameraC = &gCamera;
                    M2C_FIELD(gActor, f32 *, 0x70) = (f32) M2C_FIELD(cameraC, f32 *, 0x24);
                    M2C_FIELD(gActor, f32 *, 0x74) = (f32) M2C_FIELD(cameraC, f32 *, 0x28);
                    M2C_FIELD(gActor, f32 *, 0x78) = (f32) M2C_FIELD(cameraC, f32 *, 0x2C);
                }
                if (!(M2C_FIELD(gActor, s32 *, 0x48) & 0x1000)) {
                    M2C_FIELD(gActor, s8 *, 0x3C) = 4;
                }
                do { do { commit_actor_attack(attackId & 0xFF); } while (0); } while (0);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

