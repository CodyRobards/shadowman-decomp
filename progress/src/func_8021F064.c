s32 func_80103480(void *, void *, s32);
void func_801133B0(void *, void *, void *);
void matrix_set_identity_f(void *);
void convert_float_matrix_to_fixed(void *, void *);
void build_view_matrix_4x4(void *, void *);
extern s32 gFrameBufferIndex;
extern char D_80052780[];
extern char D_800538C8[];
extern s32 D_80058E00;
extern s32 D_80058E04;
extern s32 D_80058E08;
extern s32 D_80058E0C;
extern s32 D_80058E10;
extern char D_80058E20[];
extern char D_80058E68[];
extern char D_80058EA8[];
extern u8 *gView;

typedef struct S_func_8021F064_arg0 {
    char unk_00[0x28];
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30[3];
    f32 unk_3C;
} S_func_8021F064_arg0;

void func_8021F064(void) {
    S_func_8021F064_arg0 sp10;

    D_80058E0C = 0;
    D_80058E08 = 0;
    D_80058E10 = 0;
    matrix_set_identity_f(&sp10);
    sp10.unk_28 = *(f32 *)0x2000B0;
    convert_float_matrix_to_fixed(&sp10, D_80058E68);
    build_view_matrix_4x4(gView + 0x3C, &sp10);
    func_80103480(D_80058EA8, &sp10, 0x40);
    sp10.unk_30[0] = *(f32 *)(gView + 0x60);
    sp10.unk_30[1] = *(f32 *)(gView + 0x64) * *(f32 *)(gView + 0x104);
    sp10.unk_30[2] = *(f32 *)(gView + 0x68);
    func_801133B0(&sp10, D_80052780, &sp10);
    func_801133B0(&sp10, (char *)((gFrameBufferIndex * 0x1888) + D_800538C8), D_80058E20);
    D_80058E00 = 0;
    D_80058E04 = 0;
}

