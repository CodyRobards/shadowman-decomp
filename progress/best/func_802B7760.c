typedef struct Rec {
    s32 f00;
    s32 pad04;
    s32 f08;
    s32 f0C;
    s32 f10;
    u8 pad14;
    u8 f15;
    u8 f16;
    u8 f17;
    u8 pad18[8];
    void *f20;
    void *f24;
    struct Rec *f28;
} Rec;

extern Rec *D_8007BD88;

void func_802B7760(void) {
  s32 sentinel_const0 = 1;
    Rec *s0;
    Rec *s1;

    s0 = D_8007BD88;
    while (s0 != NULL) {
        if (s0->f17 == 1) {
            if (s0->f10 == 0) {
                func_802B98A8(s0, s0->f00, s0->f08);
            } else if (s0->f10 < 4) {
                func_802B9940(s0, s0->f00, s0->f08);
            }
        }
        s1 = s0->f28;
        if ((*(u32 *)((u8 *)s0 + 0x14) & 0xFFFF0000) == 0x1000000) {
            switch ((u32)(s0->f0C - 1)) {
            case 0:
                if (s0->f20 == NULL) func_802B79C0(s0);
                func_802B87E8(s0, s0->f00, s0->f08);
                break;
            case 1:
                if (s0->f20 == NULL) func_802B798C(s0);
                func_802B83F4(s0, s0->f00, s0->f08);
                s0->f16 = 1;
                break;
            case 2:
                if (s0->f20 == NULL) func_802B79FC(s0);
                break;
            case 3:
                func_802B9B60(s0, s0->f00, s0->f08);
                break;
            default:
                break;
            }
        }
        if (s0->f15 == sentinel_const0) {
            switch (s0->f0C - 1) {
            case 0:
                func_802B9794(s0);
                func_802B7394(s0, 0);
                break;
            case 1:
                func_802B87E8(s0, s0->f00, s0->f08);
                break;
            case 2:
                if (s0->f20 == NULL) func_802B79FC(s0);
                func_802B7A44(s0, s0->f00, s0->f08);
                break;
            case 3:
                func_802B9E10(s0, s0->f00, s0->f08);
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            default:
                func_802B7394(s0, 0);
                break;
            }
        }
        { Rec *__fence_s1; do { do { __fence_s1 = s1; } while (0); } while (0); s0 = __fence_s1; }
    }
    func_802BA2DC();
}
