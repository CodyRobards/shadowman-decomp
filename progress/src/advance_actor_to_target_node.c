/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK set_actor_state(s32);            /* extern */
M2C_UNK turn_body_toward_actor_yaw(u8);                          /* extern */
M2C_UNK commit_actor_attack(u8, void *, s32);             /* extern */
extern s32 gNodes;
extern u8 D_80052777;
extern void *gBody;
extern void *gActor;

/* Current actor record (gActor). targetNodeIndex indexes gNodes entries
 * (stride 0x34, position at +4/+8/+0xC); destX/Y/Z receive that position.
 * cooldown (+0x54) counts down by the low byte of gFrameTicks (0x80052777). */
typedef struct { unsigned char pad_0[22]; unsigned short reachedNode; unsigned char pad_18[2]; short targetNodeIndex; unsigned char pad_1C[4]; short linkedNode20; short linkedNode22; unsigned char pad_24[23]; unsigned char currentState; unsigned char savedMode; unsigned char pad_3D[7]; int flags44; int flags48; unsigned char pad_4C[8]; unsigned char cooldown; unsigned char pad_55[27]; float destX; float destY; float destZ; } __repair_record_D_8007AFF8;
/**
 * Advances the current actor toward its target path node. In mode 3 it loads that node's position as
 * the destination, arriving (switching to nextState and returning 1) when close enough, otherwise
 * attacking and turning toward it; in other modes it counts down a cooldown first.
 */
s32 advance_actor_to_target_node(s32 nextState) {
    f32 targetZ;
    s16 nodeIndex;
    s32 nextStateByte;
    u16 nodeIndexU16;

    if (((__repair_record_D_8007AFF8*)gActor)->savedMode == 3) {
        nodeIndex = ((__repair_record_D_8007AFF8*)gActor)->targetNodeIndex;
        ((__repair_record_D_8007AFF8*)gActor)->destX = (f32) M2C_FIELD(((nodeIndex * 0x34) + gNodes), f32 *, 4);
        ((__repair_record_D_8007AFF8*)gActor)->destY = (f32) M2C_FIELD((((((__repair_record_D_8007AFF8*)gActor)->targetNodeIndex) * 0x34) + gNodes), f32 *, 8);
        targetZ = M2C_FIELD((((((__repair_record_D_8007AFF8*)gActor)->targetNodeIndex) * 0x34) + gNodes), f32 *, 0xC);
        ((__repair_record_D_8007AFF8*)gActor)->destZ = targetZ;
        if ((fabsf(M2C_FIELD(gBody, f32 *, 0x24) - ((__repair_record_D_8007AFF8*)gActor)->destX) + fabsf(M2C_FIELD(gBody, f32 *, 0x2C) - targetZ)) < *(f32 *)0x213F4C) {
            nodeIndexU16 = (u16) ((__repair_record_D_8007AFF8*)gActor)->targetNodeIndex;
            ((__repair_record_D_8007AFF8*)gActor)->reachedNode = nodeIndexU16;
            nextStateByte = nextState & 0xFF;
            if ((s16) nodeIndexU16 == ((__repair_record_D_8007AFF8*)gActor)->linkedNode20) {
                ((__repair_record_D_8007AFF8*)gActor)->linkedNode20 = -1;
            }
            ((__repair_record_D_8007AFF8*)gActor)->linkedNode22 = -1;
            ((__repair_record_D_8007AFF8*)gActor)->cooldown = 0U;
            goto block_8;
        }
        ((__repair_record_D_8007AFF8*)gActor)->flags44 = (s32) (((__repair_record_D_8007AFF8*)gActor)->flags44 | 0x40);
        commit_actor_attack(((__repair_record_D_8007AFF8*)gActor)->currentState, gActor, nextState);
        turn_body_toward_actor_yaw(((__repair_record_D_8007AFF8*)gActor)->currentState);
        return 0;
    }
    ((__repair_record_D_8007AFF8*)gActor)->cooldown = (u8) (((__repair_record_D_8007AFF8*)gActor)->cooldown - D_80052777);
    if ((s8) ((__repair_record_D_8007AFF8*)gActor)->cooldown > 0) {
        return 0;
    } else {
        nextStateByte = nextState & 0xFF;
        ((__repair_record_D_8007AFF8*)gActor)->flags48 = (s32) (((__repair_record_D_8007AFF8*)gActor)->flags48 & ~0x200);
block_8:
        set_actor_state(nextStateByte);
        return 1;
    }
}
