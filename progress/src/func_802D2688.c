extern f32 gFrameDelta;
extern f32 gEffectDelta;
extern char D_8007C1AC[];
extern s32 D_8007C300;
extern s32 D_8007C304;
extern s32 D_8007C308;
extern f32 D_8007C30C;
extern f32 D_8007C310;
extern f32 D_8007C314;
extern f32 gEffectFrameTimes[];

void transform_vector_by_matrix(f32, f32, f32, f32 *, void *);

void func_802D2688(s32 arg0, s32 arg1) {
    f32 vec[3];
    f32 scale;
    f32 *p;
    f32 temp;

    transform_vector_by_matrix(D_8007C30C, D_8007C310, D_8007C314, &vec[0], D_8007C1AC);
    temp = vec[0];
    scale = gEffectDelta;
    p = (f32 *)(D_8007C1AC - 0x254);
    p[0x1F4 / 4] += temp * scale;
    p[0x1F8 / 4] += vec[1] * scale;
    p[0x1FC / 4] += vec[2] * scale;
    if (D_8007C300 > 0) {
        D_8007C300 = (s32)((f32)D_8007C300 - gFrameDelta);
        if (D_8007C300 <= 0) {
            D_8007C30C = 0.0f;
            D_8007C300 = 0;
        }
    }
    if (D_8007C304 > 0) {
        D_8007C304 = (s32)((f32)D_8007C304 - gFrameDelta);
        if (D_8007C304 <= 0) {
            D_8007C310 = 0.0f;
            D_8007C304 = 0;
        }
    }
    if (D_8007C308 > 0) {
        D_8007C308 = (s32)((f32)D_8007C308 - gFrameDelta);
        if (D_8007C308 <= 0) {
            D_8007C314 = 0.0f;
            D_8007C308 = 0;
        }
    }
}

