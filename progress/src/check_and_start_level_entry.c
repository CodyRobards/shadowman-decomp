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

s32 task_is_active();
void set_flag(s32);
s32 flag_is_set(s32);
void start_level_entry(s32);
extern u8 gLevelEntryOverrideTable[];
extern s32 gEffectTriggerDone;
extern s32 gLevelId;
extern s32 gCamera[];
extern s8 gAreaId;
extern M2C_UNK gSavedCameraPos;
extern s32 gLevelEntryPending;
extern u8 gGameMode;
/* Flag byte right after gGameMode: gates the override-table path below and
 * update_camera_texture in the camera setup. Exact meaning unproven. */
extern u8 D_8007DC05;

typedef struct { s32 m0; s32 m1; s32 m2; } Words3;
/* One row of gLevelEntryOverrideTable, viewed as an array struct (the cast
 * shape below is load-bearing for matching). */
struct LevelEntryOverrideRows { struct { s32 entryIndex; s32 flagId; } e[1]; };

/**
 * Chooses which per-level entry to start when entering an area. In special game modes 4/5 it starts
 * the gAreaId entry directly; otherwise it saves the camera position, handles level 0x10's three-task
 * special case (entries 6/7), and otherwise uses the level's override-table entry once (falling back
 * to the area entry if that start stays pending).
 */
void check_and_start_level_entry(void) {
    Words3 *src;
    Words3 *dst;
    s32 task11Active;
    s32 task10Active;
    s32 activeTaskCount;
    s32 var_a0;
    void *levelOverrideRow;

    if ((u32) (gGameMode - 4) >= 2U) {
        dst = (Words3 *)&gSavedCameraPos;
        src = (Words3 *)&gCamera[0];
        *dst = *(Words3 *)((s32 *)src + 9);
        task10Active = task_is_active(0x10);
        task11Active = task_is_active(0x11);
        activeTaskCount = (task10Active & 0xFF) + (task11Active & 0xFF) + (task_is_active(0x1C) & 0xFF);
        if ((gLevelId == 0x10) && (activeTaskCount == 3) && (flag_is_set(0x20) == 0)) {
            if (flag_is_set(0xE) != 0) {
                start_level_entry(6);
            } else {
                start_level_entry(7);
            }
            set_flag(0xF);
            gEffectTriggerDone = 1;
            return;
        }
        if ((D_8007DC05 != 0) || (gAreaId != -1)) {
            { u8 *overrideTableBytes = gLevelEntryOverrideTable; levelOverrideRow = overrideTableBytes + gLevelId * 8; }
            if ((M2C_FIELD(levelOverrideRow, s32 *, 0) != -1) && (flag_is_set(M2C_FIELD(levelOverrideRow, s32 *, 4)) == 0)) {
                set_flag(((struct LevelEntryOverrideRows *)gLevelEntryOverrideTable)->e[gLevelId].flagId);
                start_level_entry(((struct LevelEntryOverrideRows *)gLevelEntryOverrideTable)->e[gLevelId].entryIndex);
                if (gLevelEntryPending == 1) {
                    goto block_12;
                }
            } else {
                goto block_13;
            }
        }
    } else {
block_12:
block_13:
        start_level_entry((s32) gAreaId);
    }
}
