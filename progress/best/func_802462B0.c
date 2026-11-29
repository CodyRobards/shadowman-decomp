extern s32 D_8002D480;
extern s32 D_8002D4B8;
extern s32 D_800707A8;
s32 func_80246610(s32, s16);
s16 func_8023648C(s32);
s32 func_80246460(s32 *, s32);
void func_8011BA20(void *, s32, s32);
void func_80104DE0(s32);

void func_802462B0(void *arg0) {
    s32 buf[22];
    void *var_s0;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s1;
    s32 *var_s3;

    var_s3 = NULL;
    *(s32 **)((s8 *)arg0 + 8) = NULL;
    temp_v0 = func_80246610(*(s32 *)((s8 *)arg0 + 0x10), *(s16 *)((s8 *)arg0 + 0x14));
    if (temp_v0 != 0) {
        var_s1 = D_8002D480;
        temp_v1 = D_8002D480 + func_8023648C(temp_v0);
        var_s3 = &D_800707A8;
        D_8002D480 = temp_v1;
        if (var_s1 < temp_v1) {
            var_s0 = (void *)((s8 *)&D_800707A8 + var_s1 * 0x5C);
            do {
                func_80246460(buf, temp_v0);
                func_8011BA20(var_s0, 0, 0x54);
                ((s32 *)var_s0)[0] = buf[0];
                ((s32 *)var_s0)[1] = 0;
                ((s32 *)var_s0)[3] = buf[1];
                ((s32 *)var_s0)[4] = buf[3];
                ((s32 *)var_s0)[5] = buf[4];
                ((s32 *)var_s0)[7] = buf[6];
                ((s32 *)var_s0)[6] = buf[5];
                ((s32 *)var_s0)[8] = buf[7];
                ((s32 *)var_s0)[9] = buf[8];
                ((s32 *)var_s0)[10] = buf[9];
                ((s32 *)var_s0)[12] = buf[11];
                ((s32 *)var_s0)[11] = buf[10];
                ((s32 *)var_s0)[13] = buf[12];
                ((s32 *)var_s0)[15] = buf[13];
                ((s32 *)var_s0)[14] = buf[14];
                ((s32 *)var_s0)[16] = *(s32 *)((buf[2] * 4) + (s8 *)&D_8002D4B8);
                ((s32 *)var_s0)[17] = buf[15];
                ((s32 *)var_s0)[18] = buf[16];
                ((s32 *)var_s0)[19] = buf[17];
                ((s32 *)var_s0)[20] = buf[18];
                ((s32 *)var_s0)[21] = buf[19];
                var_s1 += 1;
                ((s32 *)var_s0)[22] = buf[20];
                var_s0 = (s8 *)var_s0 + 0x5C;
            } while (var_s1 < D_8002D480);
        }
        func_80104DE0(temp_v0);
    }
    *(s32 **)((s8 *)arg0 + 8) = var_s3;
}
