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

s32 invoke_callback_on_flagged_objects();
extern s32 *gDefaultListHead;
extern s32 gObjectListHeads;
extern s32 gTeamListHeads;
extern s32 gHighestModelEntryIndex;

/**
 * Runs a callback over the game's object lists for one flag mask. For each list index up to
 * gHighestModelEntryIndex it calls invoke_callback_on_flagged_objects on the team list head when bit 0
 * of flagMask is set, and on the object list head when any other bit is set; the callee only fires the
 * callback on nodes whose +0x18 flags intersect the mask. Afterwards, if bit 1 is set, it also runs
 * the callback over the default list. The known caller passes mask 0x10000 with a ROM callback
 * pointer.
 */
void invoke_callback_on_all_object_lists(s32 flagMask, s32 callback) {
    s32 var_s0;
    s32 listIndex;

    listIndex = 0;
    if ((gHighestModelEntryIndex + 1) > 0) {
        do {
            if (flagMask & 1) {
                invoke_callback_on_flagged_objects(*(s32 *)*(s32 *)((listIndex * 4) + gTeamListHeads), flagMask, callback);
            }
            if (flagMask & ~1) {
                invoke_callback_on_flagged_objects(*(s32 *)*(s32 *)((listIndex * 4) + gObjectListHeads), flagMask, callback);
            }
            listIndex += 1;
        } while (listIndex < (gHighestModelEntryIndex + 1));
    }
    if (flagMask & 2) {
        invoke_callback_on_flagged_objects(*gDefaultListHead, flagMask, callback);
    }
}

