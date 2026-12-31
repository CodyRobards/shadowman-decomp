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

extern f32 gFrameDelta;

typedef struct { unsigned char pad_0[24]; float field_18; unsigned char pad_1C[80]; void * field_6C; } __repair_record_temp_a0;
/**
 * Actor behaviour tick called through the actor update table (entry+8 is the actor node, as in
 * update_actor_turn_state; actor+0x6C points at its behaviour phase word). Phase 3 raises the value at
 * actor+0x18 by gFrameDelta * const(0x202D90) and switches phase to 1 once it passes const(0x202D94);
 * phase 4 lowers it by gFrameDelta * const(0x202D98) and switches phase to 2 once it drops below
 * const(0x202D9C).
 */
void update_actor_ramp_state(void *entry) {
    f32 raisedValue;
    f32 loweredValue;
    s32 *phasePtr;
    s32 phase;
    void *actor;

    actor = M2C_FIELD(entry, void **, 8);
    phasePtr = ((__repair_record_temp_a0*)actor)->field_6C;
    phase = *phasePtr;
    switch (phase) {                              /* irregular */
    case 3:
        raisedValue = ((__repair_record_temp_a0*)actor)->field_18 + (gFrameDelta * *(f32 *)0x202D90);
        ((__repair_record_temp_a0*)actor)->field_18 = raisedValue;
        if (*(f32 *)0x202D94 < raisedValue) {
            *phasePtr = 1;
            return;
        }
        return;
    case 4:
        loweredValue = ((__repair_record_temp_a0*)actor)->field_18 - (gFrameDelta * *(f32 *)0x202D98);
        ((__repair_record_temp_a0*)actor)->field_18 = loweredValue;
        if (loweredValue < *(f32 *)0x202D9C) {
            *phasePtr = 2;
            return;
        }
        break;
    }
}

