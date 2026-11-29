extern char D_8004EE28[];
extern u8 D_8004EDEC;
extern s32 D_8004EDF0;

typedef struct {
    u8 b[6];
    s8 tail[2];
} Buf8;

void func_80114380(void)
{
    Buf8 pat;
    register s32 i;
    s32 *slot;
    s32 *slot_entry;
    u8 *dst;

    i = 0xE;
    dst = (u8 *)D_8004EE28;
    slot_entry = (s32 *)(dst + 0x38);
    do {
        *slot = 0;
        slot -= 1;
        i -= 1;
    } while (i >= 0);

    D_8004EDF0 = 1;

    pat.b[0] = 0xFF;
    pat.b[2] = 4;
    *(u16 *)&pat.tail[0] = -1;
    pat.b[3] = 1;
    pat.b[1] = 1;
    pat.tail[1] = -1;
    pat.b[4] = 0xFFFF;

    for (i = 0; i < D_8004EDEC; i++) {
        *(Buf8 *)dst = pat;
        dst += 8;
    }
    *dst = 0xFE;
}
