/* adapted from similar verified C in func_80117538 in Jeremy McGrath Super (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for ido-7.1 -O2 -mips2 -G 0 -non_shared -Xcpluscomm -Wab,-r4300_mul -woff 649,838,712, tried by autopilot */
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

extern u8 gTlbPageManager[];

typedef struct {
    char pad0[0x1614];
    u16 m1C74;
} Rec_func_80117538_D_800639B0;
typedef struct {
    char pad0[0x1582];
    u8 m17CA;
    u8 m17CB;
} Rec_func_80117538_temp_v1_2;

/**
 * Returns the next TLB slot index from the round-robin cursor at gTlbPageManager+0x1C74 (incremented
 * each call, wrapping back to 1 at 0x1F so slot 0 is never handed out). For the returned slot's entry
 * it frees the two TLB page slots listed at +0x17CA/+0x17CB (when not 0xFF): marks each page record's
 * +0x933 byte 0xFF and clears the entry byte to 0xFF. Called by map_pages_to_tlb_slot before reusing a
 * slot for a new page group.
 */
s32 alloc_next_tlb_slot(void) {
    u8 *pageManager;
char *__repair_addr;

    s32 slotIndex;
    s32 slotCursorShifted;
    u16 nextCursor;
    u16 slotCursorOld;
    u8 firstPageSlot;
    u8 secondPageSlot;
    void *slotEntry;

    pageManager = gTlbPageManager;
    slotCursorOld = (((Rec_func_80117538_D_800639B0 *) pageManager)->m1C74);
    nextCursor = slotCursorOld + 1;
    (((Rec_func_80117538_D_800639B0 *) pageManager)->m1C74) = nextCursor;
    if ((s16) nextCursor >= 0x1F) {
        (((Rec_func_80117538_D_800639B0 *) pageManager)->m1C74) = 1U;
    }
    slotCursorShifted = slotCursorOld << 0x10;
    slotIndex = slotCursorShifted >> 0x10;
    slotEntry = (slotIndex * 4) + pageManager;
    firstPageSlot = (((Rec_func_80117538_temp_v1_2 *) slotEntry)->m17CA);
    if (firstPageSlot != 0xFF) {
__repair_addr = (char *)(((firstPageSlot * 0x10) + pageManager));

        M2C_FIELD(__repair_addr, u8 *, 0x933) = 0xFF;
        (((Rec_func_80117538_temp_v1_2 *) slotEntry)->m17CA) = 0xFFU;
    }
    secondPageSlot = (((Rec_func_80117538_temp_v1_2 *) slotEntry)->m17CB);
    if (secondPageSlot != 0xFF) {
        M2C_FIELD(((secondPageSlot * 0x10) + pageManager), u8 *, 0x933) = 0xFF;
        (((Rec_func_80117538_temp_v1_2 *) slotEntry)->m17CB) = 0xFFU;
    }
    return slotIndex;
}
