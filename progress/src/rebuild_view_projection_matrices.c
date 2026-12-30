s32 copy_memory_bytes(void *, void *, s32);
void multiply_matrix_4x4(void *, void *, void *);
void matrix_set_identity_f(void *);
void convert_float_matrix_to_fixed(void *, void *);
void build_view_matrix_4x4(void *, void *);
extern s32 gFrameBufferIndex;
extern char D_80052780[];
extern char D_800538C8[];
extern s32 D_80058E00;
extern s32 gDisplayNodeListHead;
extern s32 gDisplayEntryCount;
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

/**
 * Rebuild the frame's matrices at the end of update_active_camera: clear state words gDisplayEntryCount/0C/10,
 * make an identity 4x4 float matrix with element +0x28 set from the ROM constant at 0x2000B0 and
 * convert it to fixed point at D_80058E68, build the 4x4 view matrix from gView+0x3C into the same
 * buffer and copy it to D_80058EA8, restore the view translation (y scaled by the aspect at
 * gView+0x104) into +0x30, then multiply by the matrix at D_80052780 and by the current framebuffer's
 * matrix into D_80058E20, finally clearing D_80058E00/04.
 */
void rebuild_view_projection_matrices(void) {
    S_func_8021F064_arg0 matrix;

    D_80058E0C = 0;
    gDisplayEntryCount = 0;
    D_80058E10 = 0;
    matrix_set_identity_f(&matrix);
    matrix.unk_28 = *(f32 *)0x2000B0;
    convert_float_matrix_to_fixed(&matrix, D_80058E68);
    build_view_matrix_4x4(gView + 0x3C, &matrix);
    copy_memory_bytes(D_80058EA8, &matrix, 0x40);
    matrix.unk_30[0] = *(f32 *)(gView + 0x60);
    matrix.unk_30[1] = *(f32 *)(gView + 0x64) * *(f32 *)(gView + 0x104);
    matrix.unk_30[2] = *(f32 *)(gView + 0x68);
    multiply_matrix_4x4(&matrix, D_80052780, &matrix);
    multiply_matrix_4x4(&matrix, (char *)((gFrameBufferIndex * 0x1888) + D_800538C8), D_80058E20);
    D_80058E00 = 0;
    gDisplayNodeListHead = 0;
}

