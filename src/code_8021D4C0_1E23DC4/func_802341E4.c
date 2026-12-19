#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct {
    f32 pos[3];
    f32 vel[3];
    f32 rot[3];
    f32 tgt[3];
    u8 pad30[0x3C];
    u8 unk6C[1];
} CamObj;

typedef struct {
    u8 pad[0x190];
    s8 stickX;
    s8 stickY;
} CtlState;

void func_80236A18(f32 *, f32 *, f32 *);
void func_802399E4(f32);
void func_80239FCC(void *, void *, void *);
extern f32 D_8002D2E0[];
extern f32 D_8002D2F0[];
extern f32 D_8002D300[];
extern s32 D_8002D310;
extern f32 D_8002D314;
extern s32 D_8002D318;
extern f32 D_8002D360[9];
extern s32 D_80052770[];
extern CtlState D_80058F08;
extern s32 D_800590B0;
extern f32 D_8005EA20[3];
extern S_D_80075568_Layout D_80075568;
extern f64 fabs(f64);

static inline void xform(f32 *dst, f32 *v, f32 *m)
{
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    dst[0] = x * m[0] + y * m[1] + z * m[2];
    dst[1] = x * m[3] + y * m[4] + z * m[5];
    dst[2] = x * m[6] + y * m[7] + z * m[8];
}

void func_802341E4(void *a0)
{
    CamObj *arg0 = a0;
    f32 sp10[3];
    f32 sp20[3];
    f32 rate;
    f32 cur;
    f32 ad;
    f32 k;
    f32 v;
    s32 d;
    s32 s;

    if (D_8002D318 != 0) {
        D_8002D314 += (f32)(D_80052770[1] + 1);
        rate = *(f32 *)0x202300;
        if (*(f32 *)0x2022FC <= D_8002D314) {
            D_8002D318 = 0;
            D_8002D314 = 0.0f;
            return;
        }
        func_802399E4(D_80074BC0);
        xform(sp20, D_8005EA20, D_8002D360);
        D_8005EA20[0] = sp20[0];
        D_8005EA20[1] = sp20[1];
        D_8005EA20[2] = sp20[2];
        arg0->pos[0] = D_80075568.pos.x + sp20[0];
        arg0->pos[1] = D_80075568.pos.y + sp20[1];
        arg0->pos[2] = D_80075568.pos.z + sp20[2];
        func_80236A18(arg0->pos, &D_80075568.pos.x, sp20);
        ad = sp20[0];
        k = *(f32 *)0x202304;
        sp20[0] = k - ad;
        sp20[1] = k - sp20[1];
        arg0->tgt[0] = sp20[0];
        arg0->tgt[1] = sp20[1];

        cur = arg0->rot[0];
        d = arg0->tgt[0] - cur;
        ad = fabs(d);
        if (d >= 0) {
            if (*(f32 *)0x202308 < ad) {
                arg0->rot[0] = v = cur - (k - ad) / rate;
                if (v < 0.0f) {
                    arg0->rot[0] = v + k;
                }
            } else {
                arg0->rot[0] = cur + ad / rate;
            }
        } else {
            if (*(f32 *)0x20230C < ad) {
                arg0->rot[0] = v = cur + (k - ad) / rate;
                if (*(f32 *)0x202310 < v) {
                    arg0->rot[0] = v - k;
                }
            } else {
                arg0->rot[0] = cur - ad / rate;
            }
        }

        { f32 delta = arg0->tgt[1]; cur = arg0->rot[1]; delta -= cur; d = delta; }
        ad = fabs(d);
        if (d >= 0) {
            if (*(f32 *)0x202314 < ad) {
                k = *(f32 *)0x202318;
                arg0->rot[1] = v = cur - (k - ad) / rate;
                if (v < 0.0f) {
                    arg0->rot[1] = v + k;
                }
            } else {
                arg0->rot[1] = cur + ad / rate;
            }
        } else {
            if (*(f32 *)0x20231C < ad) {
                k = *(f32 *)0x202320;
                arg0->rot[1] = v = cur + (k - ad) / rate;
                if (*(f32 *)0x202324 < v) {
                    arg0->rot[1] = v - k;
                }
            } else {
                arg0->rot[1] = cur - ad / rate;
            }
        }
    } else {
        if (D_800590B0 & 8) {
            arg0->vel[2] += D_8002D300[D_8002D310] * D_80074BC0;
        } else if (D_800590B0 & 4) {
            arg0->vel[2] -= D_8002D300[D_8002D310] * D_80074BC0;
        }
        if (D_800590B0 & 2) {
            arg0->vel[0] -= D_8002D300[D_8002D310] * D_80074BC0;
        } else if (D_800590B0 & 1) {
            arg0->vel[0] += D_8002D300[D_8002D310] * D_80074BC0;
        }
        s = D_80058F08.stickX;
        if ((s < 0 ? -s : s) >= 31) {
            arg0->tgt[1] -= s * *(f32 *)0x202328;
        }
        s = D_80058F08.stickY;
        if ((s < 0 ? -s : s) >= 31) {
            arg0->tgt[0] -= s * *(f32 *)0x20232C;
        }
        func_80239FCC(arg0->vel, sp10, arg0->unk6C);
        arg0->pos[0] += sp10[0];
        arg0->pos[1] += sp10[1];
        arg0->pos[2] += sp10[2];
        arg0->vel[0] -= arg0->vel[0] / D_8002D2F0[D_8002D310];
        arg0->vel[1] -= arg0->vel[1] / D_8002D2F0[D_8002D310];
        arg0->vel[2] -= arg0->vel[2] / D_8002D2F0[D_8002D310];
        arg0->rot[0] += (arg0->tgt[0] - arg0->rot[0]) / D_8002D2E0[D_8002D310];
        arg0->rot[1] += (arg0->tgt[1] - arg0->rot[1]) / D_8002D2E0[D_8002D310];
        arg0->rot[2] += (arg0->tgt[2] - arg0->rot[2]) / D_8002D2E0[D_8002D310];
    }
}


