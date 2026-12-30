/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

void *find_object_by_id(s32, s32);                      /* extern */
s32 stream_read_color24(s32);                             /* extern */
s16 stream_read_s16(s32);                             /* extern */
extern M2C_UNK gSystemFlags;
extern f32 D_8002D2C0;
extern f32 D_8002D2C4;
extern f32 gLightDirX;
extern f32 gLightDirY;
extern f32 gLightDirZ;
extern f32 gDefaultFadeStart;
extern f32 gDefaultFadeEnd;
extern f32 gTriggerFadeStart;
extern f32 gTriggerFadeEnd;
extern s32 gDefaultFadeColor;
extern s32 gTriggerFadeColor;
extern s32 gDirectionalLightColor;
extern s32 gLevelStream;
extern s32 D_8005EA10;
extern s32 gObjectList;
extern s32 gAmbientColor;
extern s32 D_8006A9A0;

typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
    f32 m30;
} Rec_func_8023375C_temp_s1;

/**
 * Streams one lighting/fade record from the level file: two scaled floats, the negated
 * directional-light direction, directional, ambient and a third 24-bit color, then the default and
 * trigger screen-fade mode, colors and brightness ranges, and finally four floats into the looked-up
 * object's sub-record. Called by the level loader for an object's NVRO node; the object is found with
 * find_object_by_id(objectId).
 */
void stream_lighting_and_fade_data(s32 objectId) {
    f32 scale;
    void *objectRecord;

    objectRecord = M2C_FIELD(find_object_by_id(gObjectList, objectId), M2C_UNK **, 0x6C);
    D_8002D2C0 = (f32) stream_read_s16(gLevelStream) * (scale = *(f32 *)0x2022E4);
    D_8002D2C4 = (f32) stream_read_s16(gLevelStream) * scale;
    gLightDirX = -((f32) stream_read_s16(gLevelStream) * (scale = *(f32 *)0x2022E8));
    gLightDirY = -((f32) stream_read_s16(gLevelStream) * scale);
    gLightDirZ = -((f32) stream_read_s16(gLevelStream) * scale);
    gDirectionalLightColor = stream_read_color24(gLevelStream);
    gAmbientColor = stream_read_color24(gLevelStream);
    D_8005EA10 = stream_read_color24(gLevelStream);
    M2C_FIELD(&gSystemFlags, f32 *, 4) = (f32) stream_read_s16(gLevelStream);
    D_8006A9A0 = (s32) stream_read_s16(gLevelStream);
    gDefaultFadeColor = stream_read_color24(gLevelStream);
    gDefaultFadeStart = (f32) stream_read_s16(gLevelStream);
    gDefaultFadeEnd = (f32) stream_read_s16(gLevelStream);
    gTriggerFadeColor = stream_read_color24(gLevelStream);
    gTriggerFadeStart = (f32) stream_read_s16(gLevelStream);
    gTriggerFadeEnd = (f32) stream_read_s16(gLevelStream);
    (((Rec_func_8023375C_temp_s1 *) objectRecord)->m24) = (f32) stream_read_s16(gLevelStream);
    (((Rec_func_8023375C_temp_s1 *) objectRecord)->m28) = (f32) stream_read_s16(gLevelStream);
    (((Rec_func_8023375C_temp_s1 *) objectRecord)->m2C) = (f32) stream_read_s16(gLevelStream);
    (((Rec_func_8023375C_temp_s1 *) objectRecord)->m30) = (f32) stream_read_s16(gLevelStream);
}

