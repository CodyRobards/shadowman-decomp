#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_FIELD_PTR(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s16 stream_read_s16(s32);
extern s32 gLevelStream;
/* One model float point (16 bytes): three fixed-point coordinates read
 * from the stream and scaled, plus a fourth component stored unscaled. */
typedef struct { f32 coords[3]; f32 fourth; } FloatPoint;

/**
 * Reads `count` float points from the current level stream
 * (gLevelStream): per point, three s16 stream values scaled by the
 * fixed-point constant at 0x2022E0 into coords[0..2], then a fourth
 * s16 stored unscaled. Fills the model's points section (model+0x1C
 * in load_model_from_archive, count n3 there).
 */
void load_float_points(FloatPoint *points, s32 count) {
    s32 *__base_D_8005E9FC;
    FloatPoint *p = points;
    f32 coordScale = *(f32 *)0x2022E0;
    s32 remaining = count;
    do {
        remaining -= 1;
        __base_D_8005E9FC = &gLevelStream;
        p->coords[0] = (f32)stream_read_s16(*__base_D_8005E9FC) * coordScale;
        p->coords[1] = (f32)stream_read_s16(*__base_D_8005E9FC) * coordScale;
        p->coords[2] = (f32)stream_read_s16(*__base_D_8005E9FC) * coordScale;
        p->fourth = (f32)stream_read_s16(*__base_D_8005E9FC);
        do { p++; } while (0);
    } while (remaining != 0);
}
