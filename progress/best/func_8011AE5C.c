extern s16 D_80028830;
extern f32 D_800506D0[];
extern f32 D_800508D0[];
extern f32 D_80050AD0[];
extern f32 D_80050CD0[];
extern f32 D_80050ED0[];
extern void *D_800510D0;
void *func_8011AA2C(s32);
void func_8011A8C4(void);
void func_8011ABB4(s32 *, s32);
void func_8011ACD8(s32 *, s32, s32, s32, s32, s32);

void func_8011AE5C(s32 arg0, s32 arg1) {
    __typeof__(D_80028830) mode;
    s32 sp418[16];
    s32 sp18[2];
    s32 i;
    f32 fs0 = *(f32 *)0x102878;

    do { mode = D_80028830;
    if (mode == 0) {
        func_8011A8C4();
        D_800510D0 = func_8011AA2C(0x80);
        D_80028830 = 1;
    }
    func_8011ABB4(sp418, arg1 + 0x18);
    i = 0; } while (0);
    loop_goto_1:
    if (i < 0x80)
    {
        ((f32 *)sp18)[i * 2] = ((f32 *)sp418)[i * 2];
        do { ((s32 *)sp18)[i * 2 + 1] = sp418[0xFF - i * 2]; } while (0);
        i++;
        goto loop_goto_1;
    }
}
