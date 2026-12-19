typedef struct { s16 x, y, z; } TargetPoint;
typedef struct { u16 weightIndex, unused, colorIndex; } TargetLink;
typedef struct { u16 unused[3], firstLink, rest[5]; } TargetGroup;
typedef struct { u8 header[0x14]; TargetGroup *groups; TargetPoint *points; u32 unused1c; TargetLink *links; u8 pad24[14]; u16 count; } TargetMap;
typedef struct { f32 position[3]; f32 length, endRadius, startRadius, intensity; f32 pad1c[2]; f32 x; f32 pad28[2]; f32 y; f32 pad34[2]; f32 z; } TargetLight;
s32 func_8021E320(s32);
void func_8021E3BC();
s32 func_802D0B28();
extern void *D_8005E9F0;
extern s32 D_8005E9F8;
extern s32 D_8005EA14;
extern s32 D_8005EA30;
extern TargetMap *D_80061A10;
extern s32 D_80061A20;
extern u32 D_80069720;
extern s8 D_800755D9;

void func_80237F4C(TargetLight *arg0) {
    f32 __repair_pin_0;
    u32 entryCount;
    s32 oldColor;
    u8 *undoBase;
    f32 slope, invLength, intensity, endRadius, rawIntensity;
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 temp_ft0;
    f32 temp_ft0_2;
    f32 temp_ft0_3;
    f32 temp_ft0f;
    f32 temp_ft0f_2;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_ft1f_2;
    f32 temp_ft2;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 var_fv1;
    TargetPoint *var_a1;
    s32 temp_t6;
    s32 var_t0;
    s32 var_t3;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_3;
    s32 var_v1_4;
    char *var_a3;
    s32 var_v1_2;
    char *var_t5;
    u8 temp_t1;
    void *temp_a1;
    void *temp_v0;
    void *var_a0;
    TargetLink *var_a2;
    TargetMap *map;
    s32 firstPoint, firstLink;
    void *var_t2;

    if (func_802D0B28(D_8005EA14, D_800755D9, 0) != 0) {
        temp_t6 = func_8021E320(D_80061A10->count);
        if (temp_t6 != 0) {
            endRadius = arg0->endRadius;
            temp_ft0 = arg0->startRadius;
            temp_fv1f = arg0->length;
            rawIntensity = arg0->intensity;
            var_t5 = (*(u16 **)((s8 *)D_8005E9F0 + 8));
            sp10[0] = arg0->x;
            sp10[1] = arg0->y;
            sp10[2] = arg0->z;
            sp20[0] = arg0->position[0] - (*(f32 *)((s8 *)&D_8005EA30 + 0));
            sp20[1] = arg0->position[1] - (*(f32 *)((s8 *)&D_8005EA30 + 4));
            sp20[2] = arg0->position[2] - (*(f32 *)((s8 *)&D_8005EA30 + 8));
            var_t3 = (*(s16 *)((s8 *)D_8005E9F0 + 0x20));
            temp_fv0f = *(f32 *)0x202460;
            slope = (endRadius - temp_ft0) / temp_fv1f;
            invLength = temp_fv0f / temp_fv1f;
            intensity = rawIntensity * *(f32 *)0x202464;
            if (var_t3-- != 0) {
                undoBase = (u8 *)&D_80061A20;
                var_t2 = var_t5 + 8;
loop_4:
                map = D_80061A10;
                firstLink = map->groups[*(u16 *)var_t5].firstLink;
                firstPoint = *(u16 *)((s8 *)var_t2 - 4);
                var_a2 = map->links + firstLink;
                var_a1 = map->points + firstPoint;
                temp_ft0f = (f32) (*(s16 *)((s8 *)var_t2 + 0x10)) - sp20[0];
                sp30[0] = temp_ft0f;
                temp_ft0f = sp30[0];
                temp_ft0_2 = (f32) (*(s16 *)((s8 *)var_t2 + 0x12)) - sp20[1];
                sp30[1] = temp_ft0_2;
                temp_ft0_2 = sp30[1];
                temp_fv1f_2 = (f32) (*(s16 *)((s8 *)var_t2 + 0x14)) - sp20[2];
                sp30[2] = temp_fv1f_2;
                temp_fv1f_2 = sp30[2];
                temp_ft2 = (f32) (*(u16 *)((s8 *)var_t2 + 0x16));
                temp_ft1f = temp_ft2 + temp_fv1f;
                temp_ft1 = (sp10[0] * temp_ft0f) + (sp10[1] * temp_ft0_2) + (sp10[2] * temp_fv1f_2);
                if (!((temp_ft1f * temp_ft1f) < ((temp_ft0f * temp_ft0f) + (temp_ft0_2 * temp_ft0_2) + (temp_fv1f_2 * temp_fv1f_2))) && (!(temp_ft1 < (__repair_pin_0 = 0.0f)) || !((temp_ft2 * temp_ft2) < (temp_ft1 * temp_ft1)))) {
                    var_a3 = temp_t6 + (*(u16 *)((s8 *)var_t2 + (-4)));
                    var_v1 = (*(u16 *)((s8 *)var_t2 + (-2))) - 1;
                    var_t0 = 0;
                    if (var_v1 != -1) {
                        var_a0 = (s8 *)var_a1 + 4;
                        do {
                            temp_ft1f_2 = (f32) *(s16 *)var_a1 - sp20[0];
                            sp30[0] = temp_ft1f_2;
                            temp_ft1f_2 = sp30[0];
                            temp_ft0f_2 = (f32) (*(s16 *)((s8 *)var_a0 + (-2))) - sp20[1];
                            sp30[1] = temp_ft0f_2;
                            temp_ft0f_2 = sp30[1];
                            temp_ft0_3 = (f32) (*(s16 *)((s8 *)var_a0 + 0)) - sp20[2];
                            temp_ft1_2 = (sp10[0] * temp_ft1f_2) + (sp10[1] * temp_ft0f_2) + (sp10[2] * temp_ft0_3);
                            var_v0 = 0;
                            sp30[2] = temp_ft0_3;
                            temp_ft0_3 = sp30[2];
                            if ((temp_ft1_2 > (__repair_pin_0 = 0.0f)) && (temp_ft1_2 < temp_fv1f)) {
                                var_fv1 = ((temp_ft1f_2 * temp_ft1f_2) + (temp_ft0f_2 * temp_ft0f_2) + (temp_ft0_3 * temp_ft0_3)) - (temp_ft1_2 * temp_ft1_2);
                                if (var_fv1 < (__repair_pin_0 = 0.0f)) {
                                    var_fv1 = 0.0f;
                                }
                                temp_fv0f_2 = temp_ft0 + (temp_ft1_2 * slope);
                                if (var_fv1 < (temp_fv0f_2 * temp_fv0f_2)) {
                                    temp_fv0 = temp_fv0f - (sqrtf(var_fv1) / temp_fv0f_2);
                                    var_v0 = (s32) (temp_fv0 * temp_fv0 * (temp_fv0f - (temp_ft1_2 * invLength)) * intensity);
                                    if (var_v0 != 0) {
                                        var_t0 += 1;
                                    }
                                }
                            }
                            *(s8 *)var_a3 = (s8) var_v0;
                            var_a3 += 1;
                            var_a0 += 6;
                            var_v1 -= 1;
                            var_a1++;
                        } while (var_v1 != -1);
                    }
                    if (var_t0 == 0) goto block_32;
                    var_t0 = *(u16 *)var_t2;
                    if (var_t0-- != 0) {
                    do {
                        temp_t1 = *(u8 *)(temp_t6 + var_a2->weightIndex);
                        if (temp_t1 != 0) {
                            temp_a1 = D_8005E9F8 + (var_a2->colorIndex * 8);
                            entryCount = D_80069720;
                            if (entryCount < 0xFA0U) {
                                if ((*(u8 *)((s8 *)temp_a1 + 3)) == 0) {
                                    temp_v0 = (entryCount * 8) + undoBase;
                                    (*(s32 **)((s8 *)temp_v0 + 0)) = temp_a1;
                                    oldColor = *(s32 *)((s8 *)temp_a1 + 4);
                                    D_80069720 = entryCount + 1;
                                    (*(s32 *)((s8 *)temp_v0 + 4)) = oldColor;
                                    (*(u8 *)((s8 *)temp_a1 + 3)) = 1U;
                                }
                                var_v1_2 = (*(u8 *)((s8 *)temp_a1 + 4)) + temp_t1;
                                if (var_v1_2 >= 0x100) {
                                    var_v1_2 = 0xFF;
                                }
                                (*(u8 *)((s8 *)temp_a1 + 4)) = var_v1_2;
                                var_v1_3 = (*(u8 *)((s8 *)temp_a1 + 5)) + temp_t1;
                                if (var_v1_3 >= 0x100) {
                                    var_v1_3 = 0xFF;
                                }
                                (*(u8 *)((s8 *)temp_a1 + 5)) = (u8) var_v1_3;
                                var_v1_4 = (*(u8 *)((s8 *)temp_a1 + 6)) + temp_t1;
                                if (var_v1_4 >= 0x100) {
                                    var_v1_4 = 0xFF;
                                }
                                (*(u8 *)((s8 *)temp_a1 + 6)) = (u8) var_v1_4;
                            } else {
                                return;
                            }
                        }
                        var_a2++;
                    } while (var_t0-- != 0);
                    goto block_32;
                    } else {
                        goto block_32;
                    }
                } else {
block_32:
                    var_t2 += 0x28;
                    var_t5 += 0x28;
                    if (var_t3-- == 0) {
                        goto block_33;
                    }
                    goto loop_4;
                }
            } else {
block_33:
                func_8021E3BC(temp_t6);
            }
        }
    }
}

