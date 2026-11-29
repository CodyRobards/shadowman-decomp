typedef s32 M2C_UNK; typedef s32 M2C_UNK32; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
s32 __osSiRawStartDma(M2C_UNK,M2C_UNK*); M2C_UNK func_80114380(M2C_UNK); M2C_UNK func_80114438(M2C_UNK,M2C_UNK); M2C_UNK func_80115710(); u64 func_801168A0(); M2C_UNK func_80116D80(M2C_UNK*,M2C_UNK*,M2C_UNK); M2C_UNK func_80117110(M2C_UNK*,s32,s32,M2C_UNK*,M2C_UNK*); M2C_UNK osCreateMesgQueue(M2C_UNK*,M2C_UNK*,M2C_UNK); extern s32 D_800276F0; extern M2C_UNK D_8004EDD0,D_8004EDE8,D_8004EDF0; extern s8 D_8004EDEC,D_8004EE30;
s32 func_801141E0(M2C_UNK *arg0,M2C_UNK arg1,M2C_UNK arg2){
    __typeof__(D_800276F0) mode;M2C_UNK sp20,sp40,sp58; s32 temp_s0; u64 temp_ret; u64 temp_v0;
do { do { mode = D_800276F0; } while (0); } while (0);
if (mode != 0)return 0; D_800276F0=1; temp_ret=func_801168A0(); temp_v0=temp_ret;
if(temp_v0==0){if(temp_v0==0){if((u32)temp_ret<=0x0165A0BBU)goto block_6;}else{block_6: osCreateMesgQueue(&sp40,&sp58,1);func_80117110(&sp20,0,0,&sp40,&sp58);func_80116D80(&sp40,&sp58,1);}}
D_8004EDEC=4;func_80114380(0);__osSiRawStartDma(1,&D_8004EDF0);func_80116D80(arg0,&sp58,1);temp_s0=__osSiRawStartDma(0,&D_8004EDF0);func_80116D80(arg0,&sp58,1);do { do { func_80114438(arg1,arg2); } while (0); } while (0);D_8004EE30=0;func_80115710();osCreateMesgQueue(&D_8004EDD0,&D_8004EDE8,1);return temp_s0;}
