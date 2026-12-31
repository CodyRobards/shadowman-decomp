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

extern s32 gNodes;

/**
 * Scans the four link ids (at +0x24 in the 52-byte gNodes entry for nodeIndex) and returns 1 if any
 * equals soughtNodeIndex, otherwise 0. load_level_nodes calls it for every link to check that the
 * linked node links back.
 */
s32 level_node_links_to_index(s32 nodeIndex, s32 soughtNodeIndex) {
s32 __repair_operand;

    s32 slotIndex;
    s32 found;
    void *idSlot;

    found = 0;
    slotIndex = 0;
    __repair_operand = gNodes;
    idSlot = (nodeIndex * 0x34) + __repair_operand;
loop_1:
    if (M2C_FIELD(idSlot, s32 *, 0x24) == soughtNodeIndex) {
        found = 1;
    }
    slotIndex += 1;
    idSlot += 4;
    if ((slotIndex < 4)) {
        if ((found == 0)) {
            goto loop_1;
        }
    }
    return found;
}

