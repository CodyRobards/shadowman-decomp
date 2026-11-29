typedef struct S_func_80244A58_arg0_C {
    u8 unk_00[0x24];
    f32 unk_24, unk_28, unk_2C;
    u8 unk_30[0x4A];
    s16 unk_7A;
} S_func_80244A58_arg0_C;
typedef struct S_func_80244A58_arg0 {
    u8 unk_00[8];
    s32 unk_08;
    S_func_80244A58_arg0_C *unk_0C;
    u8 unk_10[8];
    s32 unk_18;
    u8 unk_1C[0x1C];
    s32 unk_38;
} S_func_80244A58_arg0;
extern s32 D_80052774;
extern s32 func_80245684(S_func_80244A58_arg0 *);
extern void func_80245614(S_func_80244A58_arg0 *);
extern void func_8023A0DC(f32, f32, f32, void *, void *);
extern void *D_002028F0[5];

s32 func_80244A58(S_func_80244A58_arg0 *a) {
    S_func_80244A58_arg0_C *b;
    s16 temp;
    { long long phantom_wide2 = temp; }
    { long long phantom_wide = temp; }
    b = a->unk_0C;
    switch (a->unk_08) {
    case 0:
        temp = b->unk_7A;
        do { if (temp != 0) {
            a->unk_08 = 0;
        } else if (func_80245684(a)) {
            a->unk_08 = 2;
            a->unk_38 = 0;
        } } while (0);
        break;
    case 1:
        break;
    case 2: {
        s32 n;
        s32 acc;
        n = D_80052774;
        acc = a->unk_38 + n * 3;
        a->unk_38 = acc;
        if (a->unk_18 < acc) {
            do { b->unk_7A = 1; } while (0);
            a->unk_08 = 3;
        }
        break;
    }
    case 3:
    case 4:
        break;
    }
    do { func_8023A0DC(0.0f, (f32)(D_80052774 * 3), (f32)D_80052774, (void *)(b + 0x34), b); } while (0);
    do { b->unk_24 += 0.0f; } while (0);
    do { b->unk_28 += 0.0f; } while (0);
    do { b->unk_2C += 0.0f; } while (0);
    func_80245614(a);
    return 1;
}
