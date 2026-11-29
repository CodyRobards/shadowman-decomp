s32 alSndpPlay();
s32 alSndpSetFXMix();
s32 alSndpSetPan();
s32 alSndpSetVol();
s16 func_8010F020();
s32 alSndpSetPitch();
s32 func_8010FD60();
extern char D_8004DB48[];
extern f32 D_8004DF10;

s32 func_8010836C(s32 arg0, void *arg1, s32 arg2, s8 arg3) {
    char *__base_D_8004DB48;
    s16 temp_v0;
    char *var_s0;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_s0;

    var_v0 = -1;
    *(s32 *)((u8 *)arg1 + 4) = 0;
    if (arg2 != -1) {
        var_v0_2 = (arg2 * 0xC); __base_D_8004DB48 = D_8004DB48;
 temp_s0 = var_v0_2 + __base_D_8004DB48;
        do
        {
          temp_v0 = func_8010F020(arg0, *(s32 *)((*(s16 *)((u8 *)arg1 + 0xC) * 4) + (__base_D_8004DB48 - 4)));
        }
        while (0);
        *(s16 *)((u8 *)temp_s0 + 4) = temp_v0;
        if (temp_v0 >= 0) {
            *(s32 *)((u8 *)temp_s0 + 0) = 1;
            *(s8 *)((u8 *)temp_s0 + 7) = arg3;
            *(u8 *)((u8 *)temp_s0 + 6) = *(u8 *)((u8 *)arg1 + 8);
            *(u16 *)((u8 *)temp_s0 + 8) = *(s16 *)((u8 *)arg1 + 0xC);
            *(u16 *)((u8 *)temp_s0 + 0xA) = *(u16 *)((u8 *)arg1 + 0xE);
            func_8010FD60(arg0, *(s16 *)((u8 *)temp_s0 + 4));
            alSndpSetPitch(arg0, *(s32 *)((u8 *)arg1 + 0x10));
            alSndpSetFXMix(arg0, *(u8 *)((u8 *)arg1 + 9));
            alSndpSetPan(arg0, *(u8 *)((u8 *)arg1 + 0xA));
            alSndpSetVol(arg0, (s16)(s32)((f32)(s16)*(u16 *)((u8 *)arg1 + 0xE) * D_8004DF10));
            alSndpPlay(arg0);
        }
        arg2 += 1;
        var_s0 = (char *)temp_s0 + 0xC;
        if (arg2 < 0x10) {
loop_4:
            var_v0_2 = arg2 < 0x10;
            if (*(s32 *)var_s0 != 0) {
                arg2 += 1;
                var_s0 += 0xC;
                if (arg2 >= 0x10) {
                    var_v0_2 = arg2 < 0x10;
                } else {
                    goto loop_4;
                }
            }
            var_v0 = arg2;
            if (var_v0_2 == 0) {
                goto block_8;
            }
        } else {
block_8:
            var_v0 = -1;
        }
    }
    return var_v0;
}
