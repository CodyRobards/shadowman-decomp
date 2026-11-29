/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern unsigned char D_8007DC06;
extern int D_80075F4C;
s32 func_80229470();
s32 func_802294D4();
void *func_8022ADB0();
s32 func_8023040C();
extern char D_202AA8[];
extern char D_202C28[];
extern char D_202C3C[];
extern char D_246C08[];
extern s8 D_8002C1BC;
extern char D_8002DBB0[];
extern char D_8004ADF8[];
extern s32 *D_80052778;
extern char D_800596B0[];
extern void *D_80072BB0;
extern void *D_80072BB4;
extern char D_80075F20[];
extern char D_8007DB78[];

typedef struct { unsigned char pad[8]; int value; } __repair_field_8;
void func_80246DA8(void *arg0) {
char * __repair_loop_constant;

    s32 *sp10;
    s32 sp14[4];
    f32 temp_fv0;
    f32 temp_fv0f;
    void *temp_v0;
    void *temp_v0_2;
    void *var_a0;
    f32 temp;
    s32 *temp2;

    __repair_loop_constant = D_202C28;
{
    sp14[0] = (*(s32 *)((s8 *)__repair_loop_constant + 4));
    sp10 = (*(s32 **)((s8 *)__repair_loop_constant + 0));
    sp14[1] = (((__repair_field_8 *)__repair_loop_constant)->value);
    do { sp14[2] = (*(s32 *)((s8 *)__repair_loop_constant + 0xC)); sp14[3] = (*(s32 *)((s8 *)__repair_loop_constant + 0x10)); } while (0);
}
    func_8023040C(0);
    if ((*(u16 *)((s8 *)arg0 + 0xE)) & 2) {
        sp10 = D_202AA8;
    } else {
        sp10 = NULL;
    }
    D_8002C1BC = 1;
    D_80052778 = D_246C08;
    temp_v0 = func_8022ADB0(D_8004ADF8, *(s32 *)(arg0 + ((D_8007DC06 << 1))), &sp10);
    D_80072BB0 = temp_v0;
    func_80229470((((__repair_field_8 *)temp_v0)->value));
    func_802294D4(D_800596B0);
    if (arg0 == D_8002DBB0) {
        var_a0 = (*(void **)((s8 *)(((__repair_field_8 *)D_80072BB0)->value) + 4));
        if (var_a0 != NULL) {
            temp = *(f32 *)0x202C44;
            temp_fv0f = temp;
            do {
                temp_v0_2 = (*(void **)((s8 *)var_a0 + 0x28));
                if (temp_v0_2 != NULL) {
                    temp_fv0 = (*(f32 *)((s8 *)temp_v0_2 + 0xC));
                    if (!(D_80075F4C & ((u32) temp_fv0))) {
                        (*(void **)((s8 *)var_a0 + 0x28)) = NULL;
                        temp2 = (s32 *)(var_a0 + (D_8007DC06 * 4));
                        *temp2 = D_202C3C;
                    }
                }
                var_a0 = (*(void **)((s8 *)var_a0 + 0x34));
            } while (var_a0 != NULL);
        }
    }
    (*(s16 *)((s8 *)arg0 + 0xC)) = 0;
    D_80072BB4 = arg0;
}
