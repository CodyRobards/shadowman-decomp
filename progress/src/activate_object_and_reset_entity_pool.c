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

M2C_UNK reset_active_entities(void);                 /* extern */
M2C_UNK set_active_model(s32, s32, M2C_UNK);           /* extern */
extern s32 gActiveModelId;
extern void *gCurrentLevel;
extern s32 gSoundGroupIndex;
extern s32 gObjectList;
extern s32 gEntityPoolCount;
extern s32 gEntityPool;

typedef struct { unsigned char pad_0[16]; int field_10; unsigned char pad_14[8]; short field_1C; } __repair_record_D_8005E9F0;
/**
 * Activates the model for objectId (set_active_model mode 1, which loads it if needed) and mirrors the
 * active model id into gActiveModelId. If the now-current level carries an entity-pool buffer (its
 * +0x10 word, filled per model slot), it installs that buffer and its +0x1C count as
 * gEntityPool/gEntityPoolCount and resets the pool entries.
 */
void activate_object_and_reset_entity_pool(s32 objectId) {
    s32 entityPoolBuffer;

    set_active_model(gObjectList, objectId, 1);
    gActiveModelId = gSoundGroupIndex;
    entityPoolBuffer = ((__repair_record_D_8005E9F0*)gCurrentLevel)->field_10;
    if (entityPoolBuffer != 0) {
        gEntityPoolCount = (s32) ((__repair_record_D_8005E9F0*)gCurrentLevel)->field_1C;
        gEntityPool = entityPoolBuffer;
        reset_active_entities();
    }
}

