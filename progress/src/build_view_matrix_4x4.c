extern void *gView;

/**
 * Builds a 4x4 float matrix from a 3x3 rotation matrix: the rotation is transposed into the upper-left
 * 3x3, its middle column is scaled by the view aspect factor at gView+0x104, the fourth column is
 * zero, and the bottom-right element is the ROM constant at 0x200180. Callers pass the rotation at
 * gView+0x3C before converting the result to fixed point for drawing.
 */
void build_view_matrix_4x4(void *srcRotation, void *dstMatrix) {
    char *src = (char *)srcRotation;
    char *dst = (char *)dstMatrix;
    f32 srcElem8;
    f32 bottomRight;
    f32 srcElem7;

    *(f32 *)(dst + 0x0) = *(f32 *)(src + 0x0);
    *(f32 *)(dst + 0x4) = *(f32 *)(src + 0xC) * *(f32 *)((char *)gView + 0x104);
    *(f32 *)(dst + 0x8) = *(f32 *)(src + 0x18);
    *(s32 *)(dst + 0xC) = 0;
    *(f32 *)(dst + 0x10) = *(f32 *)(src + 0x4);
    *(f32 *)(dst + 0x14) = *(f32 *)(src + 0x10) * *(f32 *)((char *)gView + 0x104);
    srcElem7 = *(f32 *)(src + 0x1C);
    *(s32 *)(dst + 0x1C) = 0;
    *(f32 *)(dst + 0x18) = srcElem7;
    *(f32 *)(dst + 0x20) = *(f32 *)(src + 0x8);
    *(f32 *)(dst + 0x24) = *(f32 *)(src + 0x14) * *(f32 *)((char *)gView + 0x104);
    srcElem8 = *(f32 *)(src + 0x20);
    bottomRight = *(f32 *)0x200180;
    *(s32 *)(dst + 0x2C) = 0;
    *(s32 *)(dst + 0x30) = 0;
    *(s32 *)(dst + 0x34) = 0;
    *(s32 *)(dst + 0x38) = 0;
    *(f32 *)(dst + 0x3C) = bottomRight;
    *(f32 *)(dst + 0x28) = srcElem8;
}
