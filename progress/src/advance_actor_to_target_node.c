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

typedef struct { unsigned char pad_0[22]; unsigned short field_16; unsigned char pad_18[2]; short field_1A; unsigned char pad_1C[4]; short field_20; short field_22; unsigned char pad_24[23]; unsigned char field_3B; unsigned char field_3C; unsigned char pad_3D[7]; int field_44; int field_48; unsigned char pad_4C[8]; unsigned char field_54; unsigned char pad_55[27]; float field_70; float field_74; float field_78; } __repair_record_D_8007AFF8;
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

    if (((__repair_record_D_8007AFF8*)gActor)->field_3C == 3) {
        nodeIndex = ((__repair_record_D_8007AFF8*)gActor)->field_1A;
        ((__repair_record_D_8007AFF8*)gActor)->field_70 = (f32) M2C_FIELD(((nodeIndex * 0x34) + gNodes), f32 *, 4);
        ((__repair_record_D_8007AFF8*)gActor)->field_74 = (f32) M2C_FIELD((((((__repair_record_D_8007AFF8*)gActor)->field_1A) * 0x34) + gNodes), f32 *, 8);
        targetZ = M2C_FIELD((((((__repair_record_D_8007AFF8*)gActor)->field_1A) * 0x34) + gNodes), f32 *, 0xC);
        ((__repair_record_D_8007AFF8*)gActor)->field_78 = targetZ;
        if ((fabsf(M2C_FIELD(gBody, f32 *, 0x24) - ((__repair_record_D_8007AFF8*)gActor)->field_70) + fabsf(M2C_FIELD(gBody, f32 *, 0x2C) - targetZ)) < *(f32 *)0x213F4C) {
            nodeIndexU16 = (u16) ((__repair_record_D_8007AFF8*)gActor)->field_1A;
            ((__repair_record_D_8007AFF8*)gActor)->field_16 = nodeIndexU16;
            nextStateByte = nextState & 0xFF;
            if ((s16) nodeIndexU16 == ((__repair_record_D_8007AFF8*)gActor)->field_20) {
                ((__repair_record_D_8007AFF8*)gActor)->field_20 = -1;
            }
            ((__repair_record_D_8007AFF8*)gActor)->field_22 = -1;
            ((__repair_record_D_8007AFF8*)gActor)->field_54 = 0U;
            goto block_8;
        }
        ((__repair_record_D_8007AFF8*)gActor)->field_44 = (s32) (((__repair_record_D_8007AFF8*)gActor)->field_44 | 0x40);
        commit_actor_attack(((__repair_record_D_8007AFF8*)gActor)->field_3B, gActor, nextState);
        turn_body_toward_actor_yaw(((__repair_record_D_8007AFF8*)gActor)->field_3B);
        return 0;
    }
    ((__repair_record_D_8007AFF8*)gActor)->field_54 = (u8) (((__repair_record_D_8007AFF8*)gActor)->field_54 - D_80052777);
    if ((s8) ((__repair_record_D_8007AFF8*)gActor)->field_54 > 0) {
        return 0;
    } else {
        nextStateByte = nextState & 0xFF;
        ((__repair_record_D_8007AFF8*)gActor)->field_48 = (s32) (((__repair_record_D_8007AFF8*)gActor)->field_48 & ~0x200);
block_8:
        set_actor_state(nextStateByte);
        return 1;
    }
}

