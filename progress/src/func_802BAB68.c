extern s32 multiply_3x4_matrices(void *, void *, void *);
extern void buildYawMatrix(f32);
extern void update_object_rotation_matrix(void *);
extern void func_802685F4(void);
extern u8 gYawMatrix[];
extern f32 D_80044E94;
extern u8 gCameraSweep[];
extern u8 gCamera[];
extern s32 gUnderwater;

void func_802BAB68(void) {
    u8 *src;
    u8 *dst;
    void *temp_a0;
    f32 a, b, c, d, e, g;

    func_802685F4();
    src = gCameraSweep;
    dst = gCamera;
    a = *(f32 *)(src + 0x54);
    b = *(f32 *)(src + 0x58);
    c = *(f32 *)(src + 0x5C);
    d = *(f32 *)(src + 0x48);
    e = *(f32 *)(src + 0x4C);
    g = *(f32 *)(src + 0x50);
    *(f32 *)(dst + 0xC) = a;
    *(f32 *)(dst + 0x14) = c;
    *(f32 *)(dst + 0x10) = b;
    *(f32 *)(dst + 0x24) = d;
    *(f32 *)(dst + 0x28) = e;
    *(f32 *)(dst + 0x2C) = g;
    update_object_rotation_matrix(dst);
    if ((gUnderwater != 0) && (D_80044E94 != 0.0f)) {
        buildYawMatrix(D_80044E94);
        temp_a0 = dst + 0x34;
        multiply_3x4_matrices(temp_a0, gYawMatrix, temp_a0);
        return;
    }
    D_80044E94 = 0.0f;
}

