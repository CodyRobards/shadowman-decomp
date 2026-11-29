extern s32 D_8004AECC;
void func_80105CAC(void);
void func_80105D30(void);
void func_80105E18(void);
void func_80105EB0(void);
void func_80106184(void);
void func_80106190(void);
void func_80116D80(s32 *, s32 *, s32);

void func_801060D0(void) {
    s32 sp10;
    s32 *__base_D_8004AECC;

    { long long phantom_wide2 = sp10; }
    { long long phantom_wide = sp10; }
    __base_D_8004AECC = &D_8004AECC;

    do { func_80116D80(__base_D_8004AECC, &sp10, 1); } while (0);
    switch (sp10) {
    default:
        func_80106184();
        return;
    case 1:
        func_80105E18();
        break;
    case 0:
        func_80105EB0();
        break;
    case 2:
        func_80105CAC();
        break;
    case 3:
        func_80105D30();
        break;
    }
    func_80106190();
}
