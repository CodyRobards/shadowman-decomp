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
    u16 firstEntityIndex;
    u16 totalEntityCount;
    u16 minVertexValue;
    s16 vertexRange;
    u8 padE[0x14];
} S_802339EC_entry;

M2C_UNK compute_tree_leaf_stats(s32);        /* extern */
extern M2C_UNK gTreeWalkTotalEntityCount;
extern M2C_UNK gTreeWalkMaxVertexValue;
extern void *gCurrentLevel;
extern M2C_UNK gTreeWalkMinVertexValue;
extern M2C_UNK gTreeWalkFirstEntityIndex;

/**
 * For each level tree in gCurrentLevel (count at +0x1E), resets the tree-walk globals (first entity
 * -1, total entities 0, min vertex value 100000, max 0), runs the recursive compute_tree_leaf_stats
 * for that tree, then stores the harvested first entity index, total entity count, minimum vertex
 * value and max-minus-min-plus-one range into the level's entry array at +4. Called by
 * set_active_model when a model has no bounds yet.
 */
void compute_level_tree_summaries(void *unusedArg) {
    s32 entryIndex;
    s32 currentTree;
    void *level;

    level = unusedArg;
    if (M2C_FIELD(gCurrentLevel, s16 *, 0x1E) > 0) {
        currentTree = 0;
        entryIndex = 0;
        do {
            M2C_FIELD(&gTreeWalkFirstEntityIndex, s32 *, 0) = -1;
            M2C_FIELD(&gTreeWalkTotalEntityCount, s32 *, 0) = 0;
            M2C_FIELD(&gTreeWalkMinVertexValue, s32 *, 0) = 0x186A0;
            M2C_FIELD(&gTreeWalkMaxVertexValue, s32 *, 0) = 0;
            compute_tree_leaf_stats(currentTree);
            currentTree += 1;
            level = gCurrentLevel;
            ((S_802339EC_entry *)M2C_FIELD(level, s32 *, 4))[entryIndex].firstEntityIndex = (u16) M2C_FIELD(&gTreeWalkFirstEntityIndex, u16 *, 2);
            ((S_802339EC_entry *)M2C_FIELD(level, s32 *, 4))[entryIndex].totalEntityCount = (u16) M2C_FIELD(&gTreeWalkTotalEntityCount, u16 *, 2);
            ((S_802339EC_entry *)M2C_FIELD(level, s32 *, 4))[entryIndex].minVertexValue = (u16) M2C_FIELD(&gTreeWalkMinVertexValue, u16 *, 2);
            ((S_802339EC_entry *)M2C_FIELD(level, s32 *, 4))[entryIndex].vertexRange = (s16) ((M2C_FIELD(&gTreeWalkMaxVertexValue, u16 *, 2) - M2C_FIELD(&gTreeWalkMinVertexValue, u16 *, 2)) + 1);
            entryIndex += 1;
        } while (currentTree < M2C_FIELD(level, s16 *, 0x1E));
    }
}
