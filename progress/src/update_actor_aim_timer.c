/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 random_next();                                /* extern */
M2C_UNK set_actor_state(s32);                         /* extern */
f32 get_actor_yaw_difference();                                /* extern */
M2C_UNK update_actor_aim_yaw_step();                            /* extern */
M2C_UNK refill_turn_counter_if_facing_body();                            /* extern */
extern void *gBody;
extern void *gActor;

/**
 * Ticks the actor aim timer (+0xC0): counts down to zero and switches state via set_actor_state; when
 * expired, decrements the turn counter (+0x9E, refilling through refill_turn_counter_if_facing_body on wrap), re-arms the
 * randomized aim fields (+0xBC/+0xC0/+0xCC/+0xC8), and steps the body yaw through update_actor_aim_yaw_step when
 * the normalized yaw difference is outside the dead zone.
 */
void update_actor_aim_timer(s32 nextStateArg) {
    f32 twoPiConstant;
    f32 decrementedTimer;
    f32 timerValue;
    f32 bodyReferenceValue;
    f32 normalizedYawDifference;
    u16 decrementedCounter;

    timerValue = M2C_FIELD(gActor, f32 *, 0xC0);
    if (timerValue <= 0.0f) {
        if (M2C_FIELD(gActor, s16 *, 0xA6) < 0x33) {
            decrementedCounter = M2C_FIELD(gActor, u16 *, 0x9E) - 1;
            M2C_FIELD(gActor, u16 *, 0x9E) = decrementedCounter;
            if ((decrementedCounter << 0x10) <= 0) {
                refill_turn_counter_if_facing_body();
            }
        }
        M2C_FIELD(gActor, f32 *, 0xBC) = *(f32 *)(f32 *)0x214484;
        M2C_FIELD(gActor, f32 *, 0xC0) = (f32) M2C_FIELD(gActor, f32 *, 0xC4);
        if ((random_next() & 0x3F) >= 0x20) {
            M2C_FIELD(gActor, f32 *, 0xBC) = *(f32 *)(f32 *)0x214488;
        }
        M2C_FIELD(gActor, f32 *, 0xCC) = *(f32 *)(f32 *)0x21448C;
        bodyReferenceValue = M2C_FIELD(gBody, f32 *, 0x28);
        if (((M2C_FIELD(gActor, f32 *, 0xB4) < bodyReferenceValue) || ((u32) (M2C_FIELD(gActor, u16 *, 0x94) - 1) < 2U)) && ((M2C_FIELD(gActor, f32 *, 0xD4) - *(f32 *)0x214490) < bodyReferenceValue)) {
            M2C_FIELD(gActor, f32 *, 0xCC) = *(f32 *)(f32 *)0x214494;
        }
        if (M2C_FIELD(gActor, u16 *, 0x94) != 0) {
            M2C_FIELD(gActor, s16 *, 0xA8) = 0;
            M2C_FIELD(gActor, s16 *, 0xAE) = 0;
            normalizedYawDifference = get_actor_yaw_difference() + *(f32 *)0x214498;
            if (normalizedYawDifference < 0.0f) {
                normalizedYawDifference += *(f32 *)0x21449C;
            }
            twoPiConstant = *(f32 *)0x2144A0;
            if (twoPiConstant < normalizedYawDifference) {
                normalizedYawDifference -= twoPiConstant;
            }
            if (!(normalizedYawDifference < *(f32 *)0x2144A4)) {
                if (*(f32 *)0x2144A8 < normalizedYawDifference) {
                    update_actor_aim_yaw_step();
                    M2C_FIELD(gActor, s16 *, 0xAE) = (s16) (s8) M2C_FIELD(gActor, u8 *, 0x5C);
                }
            } else {
                update_actor_aim_yaw_step();
                M2C_FIELD(gActor, s16 *, 0xAE) = (s16) (s8) M2C_FIELD(gActor, u8 *, 0x5C);
            }
        } else if (M2C_FIELD(gActor, s16 *, 0xA8) == 0) {
            M2C_FIELD(gActor, s16 *, 0xA8) = 1;
            M2C_FIELD(gActor, s16 *, 0xAE) = 0;
            update_actor_aim_yaw_step();
            M2C_FIELD(gActor, s16 *, 0xAE) = (s16) (s8) M2C_FIELD(gActor, u8 *, 0x5C);
        }
        if (M2C_FIELD(gActor, u16 *, 0x94) != 0) {
            M2C_FIELD(gActor, f32 *, 0xC8) = *(f32 *)(f32 *)0x2144AC;
            if ((random_next() & 0x3F) >= 0x20) {
                M2C_FIELD(gActor, f32 *, 0xC8) = *(f32 *)(f32 *)0x2144B0;
            }
        }
    } else {
        decrementedTimer = timerValue - *(f32 *)0x2144B4;
        M2C_FIELD(gActor, f32 *, 0xC0) = decrementedTimer;
        if (decrementedTimer == 0.0f) {
            set_actor_state(nextStateArg & 0xFF);
        }
    }
}

