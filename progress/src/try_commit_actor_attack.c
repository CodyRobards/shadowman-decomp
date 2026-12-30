#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

f32 trace_collision(f32 *, f32 *, f32);           /* extern */
s32 reset_actor_attack_cooldown();
s32 get_actor_weapon_stat_tenths();
s32 commit_actor_attack();
extern char gWeaponInfo[];
extern void *gBody;
extern char gCamera[];
extern void *gActor;
extern f32 gSavedActorTimer;

/**
 * Checks whether the current actor can start its attack this tick: it must not be in state 1, must
 * have no weapon s16 at +0x20, its cooldown byte at +0x14 must have expired and attack flag 0x01000000
 * must be clear, a weapon stat must be present, and the actor's squared range field at +0x80 must lie
 * between the weapon entry's +0x14/+0x18 bounds squared. It then resets the attack cooldown, traces
 * the line from the camera position to the body position raised by the weapon's +0x30 height offset,
 * and if the trace is clear (trace_collision returns 0) stores the camera position into the actor,
 * sets fla
 */
s32 try_commit_actor_attack(s32 attackState) {
    char *weaponInfoBase;
void *body;
char *__repair_addr;

    s32 *camera;
    f32 cameraZ;
    f32 cameraPoint[3];
    f32 bodyPoint[3];
    f32 minRange;
    f32 maxRange;
    f32 traceResult;
    f32 actorRangeSq;
    void *weaponEntry;

    if (M2C_FIELD(gActor, u8 *, 0xE2) != 1) {
        if ((M2C_FIELD(gActor, s16 *, 0x20) == -1) && (M2C_FIELD(gActor, s8 *, 0x14) <= 0) && !(M2C_FIELD(gActor, s32 *, 0x44) & 0x01000000)) {
            if (get_actor_weapon_stat_tenths(gActor) & 0xFFFF) {
                weaponInfoBase = gWeaponInfo;
                weaponEntry = (M2C_FIELD(gActor, u8 *, 0x40) * 0x6C) + weaponInfoBase;
                minRange = M2C_FIELD(weaponEntry, f32 *, 0x14);
                actorRangeSq = M2C_FIELD(gActor, f32 *, 0x80);
                if ((minRange * minRange) < actorRangeSq) {
                    maxRange = M2C_FIELD(weaponEntry, f32 *, 0x18);
                    if (actorRangeSq < (maxRange * maxRange)) {
                        reset_actor_attack_cooldown(gActor);
                        camera = gCamera;
                        cameraPoint[0] = M2C_FIELD(camera, f32 *, 0x24);
                        cameraPoint[1] = M2C_FIELD(camera, f32 *, 0x28) + *(f32 *)0x213FE8;
                        cameraPoint[2] = M2C_FIELD(camera, f32 *, 0x2C);
                        body = gBody;
                        bodyPoint[0] = M2C_FIELD(body, f32 *, 0x24);
                        __repair_addr = (char *)(((M2C_FIELD(gActor, u8 *, 0x40) * 0x6C) + weaponInfoBase));
                        bodyPoint[1] = M2C_FIELD(body, f32 *, 0x28) + M2C_FIELD(__repair_addr, f32 *, 0x30) + *(f32 *)0x213FEC;
                        bodyPoint[2] = M2C_FIELD(body, f32 *, 0x2C);
                        traceResult = trace_collision(cameraPoint, bodyPoint, 1.0f);
                        gSavedActorTimer = traceResult;
                        if (traceResult == 0.0f) {
                            M2C_FIELD(gActor, f32 *, 0x70) = (f32) M2C_FIELD(camera, f32 *, 0x24);
                            M2C_FIELD(gActor, f32 *, 0x74) = (f32) M2C_FIELD(camera, f32 *, 0x28);
                            cameraZ = (f32) M2C_FIELD(camera, f32 *, 0x2C);
                            M2C_FIELD(gActor, s32 *, 0x44) |= 0x40;
                            M2C_FIELD(gActor, f32 *, 0x78) = cameraZ;
                            commit_actor_attack(attackState & 0xFF);
                            return 1;
                        }
                        goto block_9;
                    }
                    /* Duplicate return node #10. Try simplifying control flow for better match */
                    return 0;
                }
            }
            goto block_9;
        }
        /* Duplicate return node #10. Try simplifying control flow for better match */
        return 0;
    }
block_9:
    return 0;
}

