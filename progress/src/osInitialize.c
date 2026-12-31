extern unsigned int D_800503A0;
extern s32 D_800503A8;
extern s32 D_8000030C;
extern s8 D_8000031C;
extern s32 gOsTvType;
extern s32 gAudioClockRate;
extern char D_117720[];
unsigned int __osSetFpcCsr(unsigned int);
s32 __osGetSR(void);
s32 __osSetSR(s32);
s32 read_s32_from_cartridge_rom(s32, s32 *);
s32 si_read_word(s32, s32 *);
s32 si_write_word_checked(s32, s32);
s32 invalidate_cache_range(s32, s32);
s32 invalidate_icache(s32, s32);
void noop_stub(void);
s8 * set_mem(s8 *, s8, s32);

typedef struct { s32 a, b, c, d; } VectorCode;

void osInitialize(void) {
    s32 pifStatus;
    u32 ramSize = 0;
    VectorCode *src;

    D_800503A8 = 1;
    __osSetSR(__osGetSR() | 0x20000000);
    __osSetFpcCsr(0x01000800U);
    do {
    } while (si_read_word(0x1FC007FC, &pifStatus) != 0);
    do {
    } while (si_write_word_checked(0x1FC007FC, pifStatus | 8) != 0);
    src = (VectorCode *)D_117720;
    *(VectorCode *)0x80000000 = *src;
    *(VectorCode *)0x80000080 = *src;
    *(VectorCode *)0x80000100 = *src;
    *(VectorCode *)0x80000180 = *src;
    invalidate_cache_range(0x80000000, 0x190);
    invalidate_icache(0x80000000, 0x190);
    noop_stub();
    read_s32_from_cartridge_rom(4, (s32 *)&ramSize);
    ramSize &= ~0xFU;
    if (ramSize != 0) {
        *(u64 *)&D_800503A0 = ramSize;
    } else {
        *(u64 *)&D_800503A0 = 0x03B9ACA0U;
    }
    *(u64 *)&D_800503A0 = *(u64 *)&D_800503A0 * 3 >> 2;
    if (D_8000030C == 0) {
        set_mem(&D_8000031C, 0, 0x40);
    }
    if (gOsTvType == 0) {
        gAudioClockRate = 0x02F5B2D2;
    } else if (gOsTvType == 2) {
        gAudioClockRate = 0x02E6025C;
    } else {
        gAudioClockRate = 0x02E6D354;
    }
}
