typedef struct { char pad[0x78]; int a; int pad2; int b; } S;
extern S gLevelGaugeState;
extern short gGauge3Red, gGauge3Green, gGauge3Blue;
extern float gSpritePulseTimer, D_80030F1C;
extern int D_80075AFC;
int func_80269F4C(int a0) {
    S *s = &gLevelGaugeState;
    s->b += a0;
    if (a0 > 0) {
        gGauge3Red = 0xFF;
        gGauge3Green = 0xFF;
        gGauge3Blue = 0;
        gSpritePulseTimer = *(f32 *)0x20E25C;
        D_80030F1C = *(f32 *)0x20E25C;
    }
    if (s->b < 0) {
        a0 -= s->b;
        s->b = 0;
    } else if (s->a < s->b) {
        a0 -= s->b - s->a;
        s->b = s->a;
    }
    if (a0 != 0) {
        D_80075AFC = 1;
    }
    return a0;
}

