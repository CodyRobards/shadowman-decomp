s32 func_80260F00(void);
s32 func_80266BA4(s32, s32, s32);
extern s32 D_8002D2B4;
extern s32 *D_8002E0A0;
extern s32 D_80030C58;
extern s32 D_80030C5C;
extern s32 D_80074CF8;

struct __rows_D_80030C5C_4 { struct { s32 m0; } e[1]; };
struct __rows_D_80030C58_4 { struct { s32 m0; } e[1]; };
void func_80266C04(s32 arg0, s32 arg1_in) {
  s32 arg1;
    s32 *p;
    s32 v;
  arg1 = arg1_in;

    func_80260F00();
    if (arg0 & 1) {
        do { func_80266BA4(*(s32 *)(*(s32 *)((D_8002D2B4 * 4) + D_80030C5C)), arg0, arg1);
        v = D_80074CF8; } while (0);
        if (v != -1) {
            p = &D_80074CF8;
            do {
                func_80266BA4(*(s32 *)((((struct __rows_D_80030C5C_4 *)D_80030C5C)->e[v].m0)), arg0, arg1);
                p++;
                v = *p;
            } while (v != -1);
        }
    }
    arg0 &= ~1;
    if (arg0 != 0) {
        func_80266BA4(*(s32 *)(*(s32 *)((D_8002D2B4 * 4) + D_80030C58)), arg0, arg1);
        v = D_80074CF8;
        if (v != -1) {
            p = &D_80074CF8;
            do {
                p++;
                do { func_80266BA4(*(s32 *)((((struct __rows_D_80030C58_4 *)D_80030C58)->e[v].m0)), arg0, arg1); } while (0);
                v = *p;
            } while (v != -1);
        }
        func_80266BA4(*D_8002E0A0, arg0, arg1);
    }
}
