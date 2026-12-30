typedef struct {
    u8 pad0[0xA];
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 padE[0x80];
    u8 unk8E;
    u8 pad8F;
    s32 unk90;
} BootState;

typedef struct {
    s32 magic;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
} NmiData;

extern u8 D_34280[];
extern u8 D_4A440[];
extern s32 D_8000030C;
extern NmiData D_8000031C;
extern u8 D_103298[];
extern s32 D_80075B10;
extern u8 D_8004DF48;
extern BootState gEffectState;
void func_80116920(void);
void __osGetSR(void);
void init_main_heap(void);
void create_thread(void *, s32, s32, s32);

/**
 * Boot entry (no direct callers): zeroes the BSS span at 0x8004A440, runs the hardware init, clears
 * early boot/effect state, initialises the NMI data block under its magic, sets up the main heap, and
 * creates the main thread.
 */
void boot_game(void) {
    u32 *bss;
    u32 offset;

    bss = (u32 *)((u32)D_4A440 | 0x80000000);
    for (offset = 0; offset < (u32)D_34280; offset += 4) {
        *bss++ = 0;
    }
    func_80116920();
    __osGetSR();
    gEffectState.unk90 = 0;
    gEffectState.unk8E = 0;
    if (D_8000030C == 1 && D_8000031C.magic == 0xC0DFACE) {
        D_8000031C.unk4 = 0;
    } else {
        D_8000031C.unk4 = 0;
        D_8000031C.unk6 = 0;
        D_8000031C.magic = 0xC0DFACE;
        D_8000031C.unk8 = 0x1E;
        D_8000031C.unkA = 0;
    }
    D_80075B10 = 0xFF;
    gEffectState.unkA = 0;
    gEffectState.unkC = 0;
    gEffectState.unkD = 1;
    D_8004DF48 = 0;
    init_main_heap();
    create_thread(D_103298, 0x80, 0, 0);
}
