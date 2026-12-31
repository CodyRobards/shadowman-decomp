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

s32 mem_block_alloc_zeroed();
s32 create_list_head();
extern s32 D_8002D490;
extern s32 D_8002D494;
extern s32 D_8002D498;
extern s32 gDefaultListHead;
extern s32 gObjectListHeads;
extern s32 gTeamListHeads;
extern s32 gHighestModelEntryIndex;

/**
 * Creates the global list heads if missing: allocates zeroed arrays of gHighestModelEntryIndex+1 heads
 * for the object lists and team lists and fills each slot with a fresh head from create_list_head, then
 * creates the singleton heads D_8002D490, D_8002D494, D_8002D498 and gDefaultListHead. Called by
 * initialize_all_object_lists after those globals are cleared.
 */
void initialize_list_heads(void) {
    s32 objectCount;
    s32 teamCount;
    s32 objectHeads;
    s32 teamHeads;
    s32 objectByteOffset;
    s32 teamByteOffset;
    s32 objectIndex;
    s32 teamIndex;

    if (gObjectListHeads == 0) {
        objectCount = gHighestModelEntryIndex + 1;
        objectHeads = mem_block_alloc_zeroed(objectCount * 4, 2, 0);
        gObjectListHeads = objectHeads;
        if (objectHeads != 0) {
            objectIndex = 0;
            if (objectCount > 0) {
                do {
                    objectByteOffset = objectIndex * 4;
                    objectIndex += 1;
                    *(s32 *)(objectByteOffset + gObjectListHeads) = create_list_head();
                } while (objectIndex < objectCount);
            }
        }
    }
    if (gTeamListHeads == 0) {
        teamCount = gHighestModelEntryIndex + 1;
        teamHeads = mem_block_alloc_zeroed(teamCount * 4, 2, 0);
        gTeamListHeads = teamHeads;
        if (teamHeads != 0) {
            teamIndex = 0;
            if (teamCount > 0) {
                do {
                    teamByteOffset = teamIndex * 4;
                    teamIndex += 1;
                    *(s32 *)(teamByteOffset + gTeamListHeads) = create_list_head();
                } while (teamIndex < teamCount);
            }
        }
    }
    if (D_8002D490 == 0) {
        D_8002D490 = create_list_head();
    }
    if (D_8002D494 == 0) {
        D_8002D494 = create_list_head();
    }
    if (D_8002D498 == 0) {
        D_8002D498 = create_list_head();
    }
    if (gDefaultListHead == 0) {
        gDefaultListHead = create_list_head();
    }
}

