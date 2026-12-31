void set_mem(void *, s32, s32);
void vi_swap_context(void);
extern s32 gOsTvType;
typedef struct {
    s16 unk0;
    s16 unk2;
    u32 unk4;
    s32 *unk8;
    s32 unkC;
    u8 pad10[0x20];
} Rec_80027720;
extern Rec_80027720 D_80027720[2];
extern Rec_80027720 *gCurrentViContextPtr;
extern Rec_80027720 *gOsViContext;
extern s32 D_800277B0[];
extern s32 D_80027800[];
extern s32 D_80027850[];
extern volatile u32 D_A4400000;
/**
 * Initialises the VI (video interface): clears the two display-context records, marks both active,
 * sets the current context to the second record, picks the VI register table for the TV type at
 * 0x80000300 (0 -> table at 0x80027800, 2 -> 0x80027850, otherwise 0x800277B0), sets the framebuffer
 * field and vertical-interrupt count, waits for the VI current line register to fall to 10, clears the
 * VI control register, then swaps in the first frame.
 */
void init_vi_display_registers(void) {
    Rec_80027720 *currentContext;
    s32 tvType;

    set_mem(D_80027720, 0, 0x60);
    tvType = gOsTvType;
    gOsViContext = &D_80027720[1];
    D_80027720[1].unk2 = 1;
    D_80027720[0].unk2 = 1;
    gCurrentViContextPtr = &D_80027720[0];
    D_80027720[1].unk4 = 0x80000000;
    D_80027720[0].unk4 = 0x80000000;
    if (tvType == 0) {
        D_80027720[1].unk8 = D_80027800;
    } else if (tvType == 2) {
        D_80027720[1].unk8 = D_80027850;
    } else {
        D_80027720[1].unk8 = D_800277B0;
    }
    currentContext = gOsViContext;
    currentContext->unk0 = 0x20;
    currentContext->unkC = currentContext->unk8[1];
    while (*(volatile u32 *)0xA4400010 > 10) {
    }
    *(volatile u32 *)0xA4400000 = 0;
    vi_swap_context();
}

