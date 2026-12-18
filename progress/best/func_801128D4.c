typedef struct { s16 fc; } FxLp;
typedef struct {
    u32 input;
    u32 output;
    s16 ffcoef;
    s16 fbcoef;
    s16 gain;
    f32 rsinc;
    f32 rsval;
    s32 rsdelta;
    f32 rsgain;
    FxLp *lp;
    void *rs;
} FxDelay;
typedef struct { u8 pad[0x20]; FxDelay *delay; } Fx;
typedef struct { u8 pad[0x44]; s32 outputRate; } FxGlobals;
extern FxGlobals *D_80027410;
void func_801113CC(FxLp *lp);

s32 func_801128D4(const void *filter, s32 paramID, const void *param) {
    s32 x = paramID - 2;
    Fx *f = (Fx *)filter;
    s32 p = x % 8;
    s32 s = x / 8;
    s32 val = *(s32 *)param;
    f32 temp;
    static void *const keep[] = { &&case0_lbl, &&case1_lbl, &&case2_lbl, &&case3_lbl, &&case4_lbl, &&case5_lbl, &&case6_lbl, &&case7_lbl };

    if ((u32)p < 8)
        goto *(void *)(*(u32 *)(0x102378 + (p << 2)));
    goto done;
case0_lbl:
    f->delay[s].input = val & ~7;
    goto done;
case1_lbl:
    f->delay[s].output = val & ~7;
    goto done;
case2_lbl:
    f->delay[s].ffcoef = val;
    goto done;
case3_lbl:
    f->delay[s].fbcoef = val;
    goto done;
case4_lbl:
    f->delay[s].gain = val;
    goto done;
case5_lbl:
    temp = (f32)val * *(f32 *)0x102398;
    do { f->delay[s].rsinc = (temp + temp) / D_80027410->outputRate; } while (0);
    goto done;
case6_lbl: {
    f32 valf = (f32)val;
    u32 distance = f->delay[s].output - f->delay[s].input;
    f64 converted = (s32)distance;
    do {
        if ((s32)distance < 0)
            converted += *(f64 *)0x1023A0;
        temp = *(f32 *)0x1023A8;
    } while (0);
    f->delay[s].rsgain = valf * ((f32)converted * temp);
    goto done;
}
case7_lbl:
    if (f->delay[s].lp) {
        f->delay[s].lp->fc = val;
        func_801113CC(f->delay[s].lp);
    }
done:
    return 0;
}
