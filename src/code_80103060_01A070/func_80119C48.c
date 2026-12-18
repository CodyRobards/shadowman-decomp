#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct { u32 w0; u32 w1; } Awords19C48;
typedef union { Awords19C48 words; long long int force; } Acmd19C48;
typedef struct { u8 pad_0[0x28]; s32 *unk_28; u8 pad_2C[0xC]; s32 unk_38; } S19C48;
extern u32 D_800286A0;
#define CUR D_800286A0
u32 func_8011B51C(void);
void func_80118630(u32, s32);

#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define aClear(pkt, d, c) { Acmd19C48 *_a = (Acmd19C48 *)pkt; _a->words.w0 = SHL(2, 24, 8) | SHL(d, 0, 24); _a->words.w1 = (u32)(c); }
#define aSetBuf(pkt, i, c) { Acmd19C48 *_a = (Acmd19C48 *)pkt; _a->words.w0 = SHL(8, 24, 8) | SHL(i, 0, 16); _a->words.w1 = SHL(c, 0, 16); }
#define aLoad(pkt, s) { Acmd19C48 *_a = (Acmd19C48 *)pkt; _a->words.w0 = SHL(4, 24, 8); _a->words.w1 = (u32)(s); }
#define aMove(pkt, i, o, c) { Acmd19C48 *_a = (Acmd19C48 *)pkt; _a->words.w0 = SHL(10, 24, 8) | SHL(i, 0, 24); _a->words.w1 = SHL(o, 16, 16) | SHL(c, 0, 16); }

Acmd19C48 *func_80119C48(S19C48 *arg0_in, s16 *arg1, s32 count, s32 arg3, Acmd19C48 *p) {
    Acmd19C48 *ptr = p;
    s32 remaining = count;
    S19C48 *arg0 = arg0_in;
    s32 dmem = *arg1;
    s32 n;
    s32 len;
    s32 off;
    s32 pad;
    u32 *curPtr;

    if (*arg0->unk_28 == 0) {
        aClear(ptr++, dmem, remaining << 1);
        return ptr;
    }
    while (remaining != 0) {
        curPtr = &D_800286A0;
        n = remaining;
        { { { if (arg0->unk_38 == 0) {
            CUR = func_8011B51C();
            if (CUR == 0) {
                aClear(ptr++, dmem, remaining << 1);
                return ptr;
            }
            func_80118630(CUR, 0x200);
            arg0->unk_38 = 0x100;
        } } } }
        if (arg0->unk_38 < n) {
            n = arg0->unk_38;
        }
        off = CUR & 7;
        len = (n << 1); len += off;
        if (dmem & 7) {
            pad = 8 - (dmem & 7);
        } else {
            pad = 0;
        }
        aSetBuf(ptr++, dmem + pad, len + 8 - (len & 7));
        aLoad(ptr++, (CUR & 0x1FFFFFFF) - off);
        if (off != 0 || pad != 0) {
            aMove(ptr++, dmem + off + pad, dmem, n << 1);
        }
        remaining -= n;
        dmem += n << 1;
        *curPtr += n << 1;
        arg0->unk_38 -= n;
    }
    return ptr;
}


