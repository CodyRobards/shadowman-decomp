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

s32 func_80109D88();
s32 func_8022ECC0();
s32 func_8025D6EC();
s32 func_80268ED8();
s32 func_802D1C9C();
s32 func_802D5DF0();
s32 func_802D688C();
extern s32 D_2188A0;
extern s32 D_2286E8;
extern s8 D_8002C1BC;
extern s32 D_8002D420;
extern s32 D_800458F4;
extern u8 D_80045C48;
extern f32 D_80045C4C;
extern s32 *D_80045F84;
extern s32 D_80045F88;
extern s32 D_80052770;
extern s32 *D_80052778;
extern s32 D_800590C0;
extern f32 D_80074BC0;
extern s32 D_800753E4;
extern s32 D_8007BF58;
extern u8 D_8007C328;
extern s32 D_8007C440;
extern s32 D_8007DB78;
extern u8 D_8007DB7A;

void func_802D6340(void) {
    s32 *__base_D_2188A0;
    f32 temp_fv0;
    s32 *(*temp_v0)(s32 *);
    s32 *__base_D_8007BF58;

    __base_D_8007BF58 = &D_8007BF58;
for (;;)
{
    if ((func_802D688C() != 0) && ((*(s32 *)((s8 *)__base_D_8007BF58 + 0x370)) < *(*(s32 **)((s8 *)__base_D_8007BF58 + 4)))) {
        __base_D_2188A0 = &D_2188A0;
        temp_v0 = (*(s32 *(**)(s32 *))((s8 *)((*(*(s32 **)((s8 *)__base_D_8007BF58 + 0x36C)) * 2) + __base_D_2188A0) + 4));
        if (temp_v0 != NULL) {
            (*(s32 **)((s8 *)__base_D_8007BF58 + 0x36C)) = temp_v0((*(s32 **)((s8 *)__base_D_8007BF58 + 0x36C)));
        }
        (*(s32 *)((s8 *)__base_D_8007BF58 + 0x370)) = (s32) ((*(s32 *)((s8 *)__base_D_8007BF58 + 0x370)) + 1);
        continue;
    }
break;
}
    if ((D_800753E4 == 4) && (D_8007DB7A == 0) && ((*(u8 *)((s8 *)((D_800458F4 * 0x14) + D_8007C440) + 0x11)) != 0)) {
        func_8022ECC0(0x28, 0xF);
    }
    func_8025D6EC();
    func_802D5DF0();
    if ((D_80045F88 != -1) && ((D_800590C0 & 0x1000) || (D_8002D420 & 0x400))) {
        (*(s32 *)((s8 *)__base_D_8007BF58 + 0x350)) = 0;
        (*(s32 *)((s8 *)__base_D_8007BF58 + 0x358)) = 0;
        (*(s32 *)((s8 *)__base_D_8007BF58 + 0x360)) = 0;
        (*(s32 *)((s8 *)__base_D_8007BF58 + 0x364)) = 0;
        (*(s32 *)((s8 *)__base_D_8007BF58 + 0x370)) = (s32) D_80045F88;
        D_80045F88 = -1;
        (*(s32 **)((s8 *)__base_D_8007BF58 + 0x36C)) = (s32 *) D_80045F84;
    }
    if ((*(s32 *)((s8 *)__base_D_8007BF58 + 0x370)) >= *(*(s32 **)((s8 *)__base_D_8007BF58 + 4))) {
        if (func_802D688C(D_80045F88, -1, &D_80045F88) != 0) {
            if ((u32) ((*(u8 *)((s8 *)D_8007DB78 + 0x8C)) - 4) < 2U) {
                if (D_80045F88 == -1) {
                    (*(s32 *)((s8 *)D_8007DB78 + 0x90)) = 2;
                }
                func_80109D88();
                func_802D1C9C();
                D_8002C1BC = 1;
                D_80052778 = &D_2286E8;
            } else {
                func_802D1C9C(&D_8007DB78);
            }
        }
    }
    if (D_80045C48 != 0) {
        temp_fv0 = D_80045C4C - (D_80074BC0 * *(f32 *)0x21D410);
        D_80045C4C = M2C_BITWISE(f64, temp_fv0);
        if (temp_fv0 < 0.0f) {
            D_80045C48 = 0;
        }
        func_80268ED8(3, (s32) (D_80045C4C * *(f32 *)0x21D414));
    }
    if ((*(u8 *)((s8 *)((D_800458F4 * 0x14) + D_8007C440) + 0x10)) != 0) {
        if (D_8007C328 != 0) {
            func_802D1C9C(__base_D_8007BF58);
        }
    }
    (*(s32 *)((s8 *)__base_D_8007BF58 + 0x344)) = (s32) ((*(s32 *)((s8 *)__base_D_8007BF58 + 0x344)) + (*(s32 *)((s8 *)(*(s32 *)0x80052774) + 4)));
}
