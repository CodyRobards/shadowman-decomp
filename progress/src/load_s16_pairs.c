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

s16 stream_read_s16(s32);                             /* extern */
extern s32 gLevelStream;

typedef struct { short field_0; short field_2; } __repair_record_var_s0;
/**
 * Reads pairCount records from the level stream (gLevelStream) into outPairs: each record is two
 * stream_read_s16 values stored as the two s16 fields of a 4-byte pair, advancing the destination by 4
 * bytes per record. Callers pass a model part's pair array (model+0x24) and its count (model+0x38)
 * while loading a model.
 */
void load_s16_pairs(void *outPairs, s32 pairCount) {
    s32 *__base_D_8005E9FC;
    s32 var_s1;
    void *var_s0;

    var_s0 = outPairs;
    var_s1 = pairCount;
    do {
        var_s1 -= 1;
        __base_D_8005E9FC = &gLevelStream;
        ((__repair_record_var_s0*)var_s0)->field_0 = stream_read_s16((*__base_D_8005E9FC));
        ((__repair_record_var_s0*)var_s0)->field_2 = stream_read_s16((*__base_D_8005E9FC));
        var_s0 += 4;
    } while (var_s1 != 0);
}

