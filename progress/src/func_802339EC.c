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

typedef struct {
    u8 pad0[6];
    u16 f6;
    u16 f8;
    u16 fA;
    s16 fC;
    u8 padE[0x14];
} S_802339EC_entry;

M2C_UNK compute_tree_leaf_stats(s32);        /* extern */
extern M2C_UNK gTreeWalkTotalEntityCount;
extern M2C_UNK gTreeWalkMaxVertexValue;
extern void *gCurrentLevel;
extern M2C_UNK gTreeWalkMinVertexValue;
extern M2C_UNK gTreeWalkFirstEntityIndex;

void func_802339EC(void *arg1) {
    s32 var_idx;
    s32 var_s1;
    void *var_a1;

    var_a1 = arg1;
    if (M2C_FIELD(gCurrentLevel, s16 *, 0x1E) > 0) {
        var_s1 = 0;
        var_idx = 0;
        do {
            M2C_FIELD(&gTreeWalkFirstEntityIndex, s32 *, 0) = -1;
            M2C_FIELD(&gTreeWalkTotalEntityCount, s32 *, 0) = 0;
            M2C_FIELD(&gTreeWalkMinVertexValue, s32 *, 0) = 0x186A0;
            M2C_FIELD(&gTreeWalkMaxVertexValue, s32 *, 0) = 0;
            compute_tree_leaf_stats(var_s1);
            var_s1 += 1;
            var_a1 = gCurrentLevel;
            ((S_802339EC_entry *)M2C_FIELD(var_a1, s32 *, 4))[var_idx].f6 = (u16) M2C_FIELD(&gTreeWalkFirstEntityIndex, u16 *, 2);
            ((S_802339EC_entry *)M2C_FIELD(var_a1, s32 *, 4))[var_idx].f8 = (u16) M2C_FIELD(&gTreeWalkTotalEntityCount, u16 *, 2);
            ((S_802339EC_entry *)M2C_FIELD(var_a1, s32 *, 4))[var_idx].fA = (u16) M2C_FIELD(&gTreeWalkMinVertexValue, u16 *, 2);
            ((S_802339EC_entry *)M2C_FIELD(var_a1, s32 *, 4))[var_idx].fC = (s16) ((M2C_FIELD(&gTreeWalkMaxVertexValue, u16 *, 2) - M2C_FIELD(&gTreeWalkMinVertexValue, u16 *, 2)) + 1);
            var_idx += 1;
        } while (var_s1 < M2C_FIELD(var_a1, s16 *, 0x1E));
    }
}

