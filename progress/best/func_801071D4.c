typedef s32 (*__dummy_function_type)(void);
s32 func_80116D80(void *, s16 **, s32);
void func_80106C34(void);
void func_80106E34(s16 *);
void func_80106F38(void);
void func_80107018(void);
extern char D_8004B44C[];

void func_801071D4(void) {
    s16 *message;

    for (;;) {
        func_80116D80(D_8004B44C, &message, 1);
        switch (*message) {
        case 3:
            func_80106F38();
            break;
        case 2:
            func_80107018();
            break;
        default:
            break;
        case 0:
            func_80106C34();
            break;
        case 1:
            func_80106E34(message);
            break;
        }
    }
}
