extern s32 transformVector(f32, f32, f32, f32 *, void *);
extern u8 *gView;

s32 classify_sphere_vs_frustum(f32 *arg0) {
    f32 out[3];
    f32 w;
    f32 ratio;
    f32 k;
    s32 ret;
    ret = 1;
    transformVector(arg0[0] - ((f32 *)gView)[0], arg0[1] - ((f32 *)gView)[1], arg0[2] - ((f32 *)gView)[2], out, gView + 0x3C);
    w = arg0[3];
    if (out[2] + w <= 0.0f) {
        return 1;
    }
    k = w * *(f32 *)0x202290;
    if (out[2] < fabs(out[0]) - k) {
        return 1;
    }
    ratio = *(f32 *)(gView + 0xCC) / *(f32 *)(gView + 0xD0);
    if (out[2] < fabs(out[1]) - k * ratio) {
        return 1;
    }
    if (out[2] < fabs(out[0]) + k) {
        return 2;
    }
    if (out[2] < fabs(out[1]) + k * ratio) {
        return 2;
    }
    return 4;
}
