s32 func_80114D60(s32, s32, s32, s32 *);
s32 func_80115120(s32, s32, s32, s32 *, s32);
s32 func_802DC87C(void *, void *, u8, s16 *, u32, u16 *, s32);
s32 func_802DE1B0(void *, s32, s32, s32, s32, s32 *);
s32 func_802DE974(void *, void *, s32, u32);
s32 func_802DECCC(void *);
s32 func_802DED94(void *);

s32 func_802DC650(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 sp127;
    s32 unksp123;
    s32 unksp142;
    u8 sp20[0x100];
    s32 sp120;
    s16 sp124;
    
    s8 sp128;
    s16 sp12A;
    u8 sp12F[0x11];
    s32 sp140;
    s16 sp144;
    u16 sp146;
    s32 v0;
    s32 v0_w1;
    s32 v0_w2;
    s32 v0_w3;
    s32 v0_w4;
    s32 v0_w5;
s32 __repair_phase_v0;
    s32 v1;
    s32 v1_2;
    u32 s0;
    u8 s1_1;
    u8 s1_2;
    u8 s1_w1;
    u8 s3;
    sp144 = 0;
    if (!(arg1 & 0xFFFF)) {
      return 5;
    }
    v0 = 5;
    if (arg2 == 0) return v0;
    if (*(s32 *)arg0 & 1) { goto __repair_guard_body; }
return 5;
__repair_guard_body: {
        v0_w1 = 2;
        if (func_802DECCC(arg0) != 2) {
            if (*(u8 *)((u8 *)arg0 + 0x65) != 0) {
                *(u8 *)((u8 *)arg0 + 0x65) = 0;
                v0_w1 = func_802DED94(arg0);
            } else v0_w1 = 0;
            if (v0_w1 == 0) {
                v0_w1 = func_802DE1B0(arg0,arg1 & 0xFFFF,arg2,arg3,arg4,&sp140);
                if (v0_w1 == 0) {
                    if (sp140 == -1) {
                      return 5;
                    }
                    do { v0_w2 = func_80114D60(*(s32 *)((u8 *)arg0+4),*(s32 *)((u8 *)arg0+8),(*(u16 *)((u8 *)arg0+0x5E)+*(u16 *)((u8 *)&sp140+2)) & 0xFFFF,&sp120); } while (0);
                    if (v0_w2 == 0) {
                        s1_1=sp127; s3=s1_1; s0=s3 & 0xFF;
                        if (s0 < *(u8 *)((u8 *)arg0+0x64)) {
                            do {
                                v0_w3=func_802DE974(arg0,sp20,0,s0);
                                if(v0_w3) return v0_w3;
                                do { v0_w4=func_802DC87C(arg0,sp20,sp127,&sp144,s0,&sp146,1); } while (0);
                                if(v0_w4) return v0_w4;
                                __repair_phase_v0=func_802DE974(arg0,sp20,1,s0);
                                do { if(__repair_phase_v0) return __repair_phase_v0; } while (0);
                                if(sp146 == 1) break;
                                s3=(u8)sp146; s1_w1=*((u8 *)&sp146+1); s0=s3 & 0xFF;
                                if(s0 >= *(u8 *)((u8 *)arg0+0x64)) break;
                            } while(1);
                            if(s3 >= *(u8 *)((u8 *)arg0+0x64)) return 3;
                            v1=15; 
                            do { sp12F[v1+1]=0; v1--; } while(v1>=0);
                            sp120=0; sp124=0; s1_2=0; sp12A=0;
                            v1_2=3;
                            do { ((u8 *)&unksp123)[v1_2+0xC]=0; v1_2--; } while(v1_2>=0);
                            sp128=0;
                            v0_w5=func_80115120(*(s32 *)((u8 *)arg0+4),*(s32 *)((u8 *)arg0+8),(*(u16 *)((u8 *)arg0+0x5E)+*(u16 *)((u8 *)&unksp142+2)) & 0xFFFF,&sp120,0);
                            return v0_w5;
                        }
                        return 3;
                    }
                    return v0_w2;
                }
            }
        }
        return v0_w1;
    }
}
