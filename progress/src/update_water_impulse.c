typedef struct { s32 a, b, c; } Words3;
extern void update_water_effects();
void func_8025368C(s32);
extern s32 D_20DEA4[];
extern f32 gWaterLevel;
extern f32 D_80075598[];
extern s32 D_8007BDD4;
extern f32 gMotionImpulse[];

void update_water_impulse(void) {
    Words3 w;
    f32 sp20[3];
    f32 *p;
    f32 s0, s1, s2;
    Words3 *wp;

    *(Words3 *)&w = *(Words3 *)&D_20DEA4[0];
    update_water_effects();
    if (gMotionImpulse[1] == 0.0f) {
        if (D_8007BDD4 != 0) {
            func_8025368C(D_8007BDD4);
        }
        wp = &w;
        p = &D_80075598[1];
        s0 = *(f32 *)&wp->a;
        s1 = *(f32 *)&wp->b;
        s2 = *(f32 *)&wp->c;
        sp20[0] = s0 * p[0] + s1 * p[1] + s2 * p[2];
        sp20[1] = s0 * p[3] + s1 * p[4] + s2 * p[5];
        sp20[2] = s0 * p[6] + s1 * p[7] + s2 * p[8];
        gMotionImpulse[1] = gWaterLevel - (p[-3] + sp20[1]);
    }
}

