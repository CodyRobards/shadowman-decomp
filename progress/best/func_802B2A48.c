typedef struct { f32 x, y, z; } F32x3;

typedef struct {
    char pad0[0x18];
    F32x3 rotation;
    F32x3 position;
    f32 scale;
    f32 matrix[9];
    char pad58[0xC];
    s32 mesh;
    s32 field68;
    s32 field6C;
    u8 alpha;
    char pad71[0xF];
    s32 material;
    char pad84[0xC];
} RibbonDraw;

typedef struct {
    F32x3 *positions;
    F32x3 *rotations;
} RibbonPath;

typedef struct {
    u32 count;
    char pad4[0x1C];
    RibbonPath *path;
} RibbonTrail;

typedef struct {
    char pad0[0xC];
    RibbonTrail *trail;
    char pad10[0x1C];
    f32 m2C;
    f32 m30;
    char pad34[0x20];
    F32x3 pos;
    char pad60[0xC];
    char m6C[0x20];
    f32 m8C;
} RibbonActor;

typedef struct {
    char pad[0x10];
} RibbonVtx;

s32 func_8021E37C(s32);
void func_80222C6C(RibbonVtx *, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, u8 *);
void func_80222D10(RibbonVtx *, s32, s32, u8 *, F32x3 *);
void func_80239A94(f32);
void func_8025DD7C(void *, s32, s32, s32);
s32 func_80296738(s32);
s32 func_802968C0(s32, f32);
void func_802A5D00(void *, f32 *);
f32 func_802A65D0(void *, f32, f32);

extern u8 *D_8002C1B0;
extern s32 D_8002C844;
extern f32 D_8002D3C0[3][3];
extern u8 D_80036B9C[];
extern const F32x3 D_2169F0;

void func_802B2A48(RibbonActor *arg0) {
    RibbonDraw draw;
    s32 spB0;
    f32 *drawMatrix;
    volatile u64 framePadBefore;
    s32 passes;
    f32 angleStep;
    f32 spC0[3];
    f32 spD0[3];
    f32 spE0[3];
    f32 spF0[3];
    f32 sp100[9];
    f32 sp128[3];
    s32 sp138;
    u8 sp13C;
    u8 sp13D;
    u8 sp13E;
    u8 sp147;
    u8 sp14F;
    s32 sp150_0; s32 sp150_1; s32 sp150_2; s32 sp150_3; s32 sp150_4; s32 sp150_5; s32 sp150_6;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f1;
    f32 temp_f23;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s2;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_t0;
    s32 temp_t5;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v1;
    u8 temp_s3;
    u8 var_s0;
    u8 var_s1;
    u8 var_s2;
    void *temp_fp;
    void *temp_s1;
    s32 temp;
    float temp2;


    temp_v0 = func_80296738(D_8002C844);
    draw.material = temp_v0;
    if (temp_v0 != 0) {
        draw.position = ((Rec_func_802B2A48_arg0 *)arg0)->pos;
        temp2 = 0.0f;
        draw.mesh = func_802968C0(0x20, temp2);
        draw.rotation.x = temp2;
        draw.rotation.y = *(f32 *)0x2169FC;
        draw.rotation.z = (((Rec_func_802B2A48_arg0 *) arg0)->m8C);
        draw.field6C = 0;
        draw.field68 = 0;
        temp_f2 = *(f32 *)0x216A04;
        temp_f0 = ((((Rec_func_802B2A48_arg0 *) arg0)->m30) * *(f32 *)0x216A00) / (((Rec_func_802B2A48_arg0 *) arg0)->m2C);
        if (!(temp_f2 <= temp_f0)) {
            var_v1 = (s32) temp_f0;
        } else {
            var_v1 = (s32) (temp_f0 - temp_f2) | 0x80000000;
        }
        draw.alpha = (u8) var_v1;
        draw.scale = func_802A65D0(arg0, 0.5f, 0.95f);
        drawMatrix = draw.matrix;
        temp_s1 = arg0 + 0x6C;
        { func_802A5D00(temp_s1, drawMatrix); }
        { func_8025DD7C(&draw, 2, 6, -1); }
        draw.rotation.z = 0.0f;
        func_802A5D00(temp_s1, drawMatrix);
    }
    if (!((((Rec_func_802B2A48_arg0 *) arg0)->m30) <= 0.0f)) {
        *(F32x3 *)&sp100[6] = D_2169F0;
        temp_fp = (((Rec_func_802B2A48_arg0 *) arg0)->mC);
        D_8002C1B0 = D_80036B9C;
        if (((Rec_func_802B2A48_temp_fp *)temp_fp)->m0 >= 3U) {
            passes = 2;
            angleStep = (f32)(360 / passes);
            temp_t5 = (((Rec_func_802B2A48_temp_fp *) temp_fp)->m0) / 3;
            temp_f1 = *(f32 *)0x216A08;
            sp13C = 0xA0;
            sp13D = 0x13;
            sp150_3 = temp_t5;
            sp13E = 0xFF;
            var_f22 = 2.0f * (((Rec_func_802B2A48_arg0 *) arg0)->m8C);
            temp_f25 = temp_f1 / (f32) temp_t5;
            temp = temp_t5 - 1;
            sp14F = (u8) ((s32) draw.alpha / temp_t5);
            if (temp > 0) {
                f32 step = (f32)(20 / temp_t5);
                temp_f23 = *(f32 *)0x216A0C;
                temp_f26 = temp_f1;
                sp150_2 = 0;
for (;;)
{
                temp_v0_2 = func_8021E37C(0x190);
                sp138 = temp_v0_2;
                if (temp_v0_2 != 0) {
                    sp147 = draw.alpha;
                    func_80239A94(var_f22);
                    var_f20 = 0.0f;
                    var_f21 = var_f22;
                    sp150_0 = 0;
                    sp150_1 = 0;
                    sp100[6] = 0.0f;
                    if ((sp150_3 - 1) > 0) {
                        sp150_5 = 0xC;
                        sp150_6 = 0;
                        
                        sp150_4 = sp138;
                        do {
                            temp_f0_2 = sp100[6] + step;
                            sp100[6] = temp_f0_2;
                            if (sp150_0 == 0) {
                                rotateRibbon((F32x3 *)sp128, (F32x3 *)&sp100[6], D_8002D3C0);
                                func_802A5D00(M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), M2C_UNK **, 4), draw.matrix);
                                temp_f15 = (sp128[0] * draw.matrix[0]) + (sp128[1] * draw.matrix[1]) + (sp128[2] * draw.matrix[2]);
                                temp_f2_2 = (sp128[0] * draw.matrix[3]) + (sp128[1] * draw.matrix[4]) + (sp128[2] * draw.matrix[5]);
                                temp_f4 = (sp128[0] * draw.matrix[6]) + (sp128[1] * draw.matrix[7]) + (sp128[2] * draw.matrix[8]);
                                sp100[0] = temp_f15;
                                sp100[1] = temp_f2_2;
                                sp100[2] = temp_f4;
                                sp100[0] = temp_f15 + (*M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0) - (((Rec_func_802B2A48_arg0 *) arg0)->pos.x));
                                sp100[1] = temp_f2_2 + (M2C_FIELD(M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0), f32 *, 4) - (((Rec_func_802B2A48_arg0 *) arg0)->pos.y));
                                sp100[2] = temp_f4 + (M2C_FIELD(M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0), f32 *, 8) - (((Rec_func_802B2A48_arg0 *) arg0)->pos.z));
                            } else {
                                *(F32x3 *)&sp100[0] = *(F32x3 *)&sp100[3];
                            }
                            var_f21 += (f32) (0x168 / sp150_3);
                            func_80239A94(var_f21);
                            rotateRibbon((F32x3 *)sp128, (F32x3 *)&sp100[6], D_8002D3C0);
                            { func_802A5D00((u8 *)M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), void **, 4) + sp150_5, draw.matrix); }
                            temp_f2_3 = (sp128[0] * draw.matrix[0]) + (sp128[1] * draw.matrix[1]) + (sp128[2] * draw.matrix[2]);
                            temp_f15_2 = (sp128[0] * draw.matrix[3]) + (sp128[1] * draw.matrix[4]) + (sp128[2] * draw.matrix[5]);
                            temp_f4_2 = (sp128[0] * draw.matrix[6]) + (sp128[1] * draw.matrix[7]) + (sp128[2] * draw.matrix[8]);
                            sp100[3] = temp_f2_3;
                            sp100[4] = temp_f15_2;
                            sp100[5] = temp_f4_2;
                            sp100[3] = temp_f2_3 + (M2C_FIELD((sp150_6 + (u8 *)M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0)), f32 *, 0xC) - (((Rec_func_802B2A48_arg0 *) arg0)->pos.x));
                            sp100[4] = temp_f15_2 + (M2C_FIELD((sp150_6 + (u8 *)M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0)), f32 *, 0x10) - (((Rec_func_802B2A48_arg0 *) arg0)->pos.y));
                            sp100[5] = temp_f4_2 + (M2C_FIELD((sp150_6 + (u8 *)M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0)), f32 *, 0x14) - (((Rec_func_802B2A48_arg0 *) arg0)->pos.z));
                            *(F32x3 *)&spD0[0] = *(F32x3 *)&sp100[0];
                            *(F32x3 *)&spC0[0] = *(F32x3 *)&spD0[0];
                            spC0[1] += temp_f23;
                            spD0[1] -= temp_f23;
                            if (sp150_0 == 0) {
                                var_s0 = 0;
                                var_s1 = 0;
                                var_s2 = 0;
                            } else {
                                var_s2 = sp13C;
                                var_s1 = sp13D;
                                var_s0 = sp13E;
                            }
                            temp_s2 = var_s2 & 0xFF;
                            temp_s1_2 = var_s1 & 0xFF;
                            temp_s3 = sp147;
                            spB0 = var_s0 & 0xFF;
                            sp147 -= sp14F;
                            func_80222C6C(sp150_4, spC0[0], spC0[1], spC0[2], 0, 0.0f, var_f20, temp_s2, temp_s1_2, spB0, (s32) temp_s3, (s8 *) D_8002C1B0 + 0x30);
                            temp_s1_3 = sp150_1 * 0x10;
                            p8002C1B0 = D_8002C1B0;
                            temp_t0 = temp_s1_3 + 0x10;
                            func_80222C6C(sp138 + temp_t0, spD0[0], spD0[1], spD0[2], 0, temp_f26, var_f20, temp_s2, temp_s1_2, spB0, (s32) temp_s3, (s8 *) p8002C1B0 + 0x30);
                            temp_s5 = sp13C & 0xFF;
    temp_s6 = temp_s5;
                            temp_s5 = sp13D & 0xFF;
                            temp_s4 = sp13E & 0xFF;
                            *(F32x3 *)&spF0[0] = *(F32x3 *)&sp100[3];
                            *(F32x3 *)&spE0[0] = *(F32x3 *)&spF0[0];
                            var_f20 += temp_f25;
                            sp150_5 += 0xC;
                            sp150_6 += 0xC;
                            temp_f0_3 = spF0[1] - temp_f23;
                            
                            sp150_0 += 1;
                            sp150_4 += 0x40;
                            spE0[1] += temp_f23;
                            spF0[1] = temp_f0_3;
                            p8002C1B0 = D_8002C1B0;
                            func_80222C6C(sp138 + (temp_s1_3 + 0x20), spF0[0], temp_f0_3, spF0[2], 0, temp_f26, var_f20, temp_s6, temp_s5, temp_s4, (s32) sp147, p8002C1B0 + 0x30);
                            sp150_1 += 4;
                            { temp_t0 = temp_s1_3 + 0x30;
                            func_80222C6C(sp138 + temp_t0, spE0[0], spE0[1], spE0[2], 0, 0.0f, var_f20, temp_s6, temp_s5, temp_s4, (s32) sp147, D_8002C1B0 + 0x30); }
                        } while (sp150_0 < (sp150_3 - 1));
                    }
                    if (sp150_1 > 0) {
                        p8002C1B0 = D_8002C1B0;
                        func_80222D10(sp138, sp150_1, 4, p8002C1B0, arg0 + 0x54);
                    }
                    temp_t0 = sp150_2 + 1;
                    sp150_2 = temp_t0;
                    var_f22 += angleStep;
                    if (temp_t0 < passes) {
                        continue;
                    }
                }
break;
}
            }
        }
        alpha = draw.alpha;
        func_80239A94(angle);
        v = 0.0f;
        angle2 = angle;
        cnt = 0;
        base.x = 0.0f;
        for (i = 0; i < n - 1; i++) {
            base.x += step;
            if (i == 0) {
                rot.x = base.x * D_8002D3C0[0][0] + base.y * D_8002D3C0[0][1] + base.z * D_8002D3C0[0][2];
                rot.y = base.x * D_8002D3C0[1][0] + base.y * D_8002D3C0[1][1] + base.z * D_8002D3C0[1][2];
                rot.z = base.x * D_8002D3C0[2][0] + base.y * D_8002D3C0[2][1] + base.z * D_8002D3C0[2][2];
                func_802A5D00(&trail->path->rotations[0], draw.matrix);
                pts[0].x = rot.x * draw.matrix[0] + rot.y * draw.matrix[1] + rot.z * draw.matrix[2];
                pts[0].y = rot.x * draw.matrix[3] + rot.y * draw.matrix[4] + rot.z * draw.matrix[5];
                pts[0].z = rot.x * draw.matrix[6] + rot.y * draw.matrix[7] + rot.z * draw.matrix[8];
                pts[0].x += trail->path->positions[0].x - arg0->pos.x;
                pts[0].y += trail->path->positions[0].y - arg0->pos.y;
                pts[0].z += trail->path->positions[0].z - arg0->pos.z;
            } else {
                pts[0] = pts[1];
            }
            d0 = r;
            d1 = g;
            d2 = b;
            r = d0;
            b = d2;
            g = d1;
            angle2 += (f32)(360 / n);
            func_80239A94(angle2);
            rot.x = base.x * D_8002D3C0[0][0] + base.y * D_8002D3C0[0][1] + base.z * D_8002D3C0[0][2];
            rot.y = base.x * D_8002D3C0[1][0] + base.y * D_8002D3C0[1][1] + base.z * D_8002D3C0[1][2];
            rot.z = base.x * D_8002D3C0[2][0] + base.y * D_8002D3C0[2][1] + base.z * D_8002D3C0[2][2];
            func_802A5D00(&trail->path->rotations[i + 1], draw.matrix);
            pts[1].x = rot.x * draw.matrix[0] + rot.y * draw.matrix[1] + rot.z * draw.matrix[2];
            pts[1].y = rot.x * draw.matrix[3] + rot.y * draw.matrix[4] + rot.z * draw.matrix[5];
            pts[1].z = rot.x * draw.matrix[6] + rot.y * draw.matrix[7] + rot.z * draw.matrix[8];
            pts[1].x += trail->path->positions[i + 1].x - arg0->pos.x;
            pts[1].y += trail->path->positions[i + 1].y - arg0->pos.y;
            pts[1].z += trail->path->positions[i + 1].z - arg0->pos.z;
            bottom = pts[0];
            top = bottom;
            top.y += h;
            bottom.y -= h;
            if (i == 0) {
                c0 = c1 = c2 = 0;
            } else {
                c0 = r;
                c1 = g;
                c2 = b;
            }
            
            alpha -= alphaStep;
            func_80222C6C(&buf[i * 4], top.x, top.y, top.z, 0, 0.0f, v, c0, c1, c2, (u8) alpha, D_8002C1B0 + 0x30);
            func_80222C6C(&buf[cnt + 1], bottom.x, bottom.y, bottom.z, 0, u, v, c0, c1, c2, (u8) alpha, D_8002C1B0 + 0x30);
            v += dv;
            bottom2 = pts[1];
            top2 = bottom2;
            top2.y += h;
            bottom2.y -= h;
            func_80222C6C(&buf[cnt + 2], bottom2.x, bottom2.y, bottom2.z, 0, u, v, d0, d1, d2, alpha, D_8002C1B0 + 0x30);
            func_80222C6C(&buf[cnt + 3], top2.x, top2.y, top2.z, 0, 0.0f, v, d0, d1, d2, alpha, D_8002C1B0 + 0x30);
            cnt += 4;
        }
        if (cnt > 0) {
            func_80222D10(buf, cnt, 4, D_8002C1B0, &arg0->pos);
        }
        angle += halfTurn;
        j++;
    } while (0);
    if (j < count) goto next;
}

