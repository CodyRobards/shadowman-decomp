typedef struct { char pad[0x14]; s32 f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; char pad2[0x12]; u8 f3e; } A;
typedef struct { char pad[0x10]; s32 f10; char pad1[8]; s16 f1c; } B;
typedef struct { char pad[0x1C]; s8 f1c; char pad2[3]; A *a; B *b; } E;
extern s32 D_8002D2B4, D_800458D0, D_800458D4, D_8005E9D4;
extern s8 D_80075568[];
extern E *D_8007BEF0;

s32 func_802D0868(void) {
    s32 i;
    E *e;
    A *a;
    B *b;
    s32 index;
    s8 temp;

    D_800458D4 = D_800458D0 ^ 1;
    if (D_8005E9D4 >= 0) {
    for (i = 0, e = D_8007BEF0; i <= D_8005E9D4; i++, e++) {
        a = e->a;
        if (a != 0 && ((temp = a->f3e == 1) != 0)) {
            a->f14 = 0; b = e->b; a->f18 = 0; b->f10 = 0; a->f20 = 0; a->f1c = 0;
            a->f24 = 0; a->f28 = 0; b->f1c = 0;
            D_800458D4 = e->f1c;
            a->f3e = 0;
            e->f1c = -1;
            D_800458D0 = D_800458D4;
            return D_800458D4;
        }
    }
    }
    temp = D_80075568[0x71];
    if (temp != -1) {
        for (index = 0, e = D_8007BEF0; index <= D_8005E9D4; e++, index++) {
            if (e->a == 0 || e->f1c == -1 || D_80075568[0x71] == index) continue;
            a = e->a; b = e->b;
            a->f18 = 0; a->f14 = 0; a->f20 = 0; a->f24 = 0; a->f28 = 0; a->f1c = 0;
            b->f10 = 0; D_800458D4 = e->f1c;
            b->f1c = 0; a->f3e = 0; e->f1c = -1;
            D_800458D0 = D_800458D4;
            return D_800458D4;
        }
    } else {
        i = 0, e = D_8007BEF0;
        loop_goto_1:
        if (i <= D_8005E9D4)
        {
            a = e->a;
            if (a != 0 && e->f1c != -1 && D_8002D2B4 != i) {
                a->f14 = 0;
                b = e->b;
 a->f20 = 0; a->f1c = 0; a->f24 = 0; a->f18 = 0; a->f28 = 0;
                b->f10 = 0; b->f1c = 0;
                D_800458D4 = e->f1c; a->f3e = 0; e->f1c = -1;
                D_800458D0 = D_800458D4;
                return D_800458D4;
            }
            e++, i++;
            goto loop_goto_1;
        }
    }
    D_800458D0 = D_800458D4;
    for (index = 1; index <= D_8005E9D4; index++) {}
    return D_800458D4;
}
