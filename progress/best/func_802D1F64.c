extern s32 func_80104458();
extern void func_80104BC0(void*,s32);
extern s32 func_802304E0(s32);
extern void func_80104980(s16,s32,s32,s32);
extern void func_802D5B40(void);
extern void func_802D62B0(void*);
extern void func_8022F17C(u8);
extern s32 D_002188A0[];
extern void (*jtbl_218A50[])(void *);
extern s32 D_80045F84, D_80045F88, D_8004AE18, D_8007BF58;
s32 func_802D1F64(void *arg0, s32 arg1) {
 s32 i=(s16)arg1, n, type;
 s32 *p,*q;
 if(i==-1) return 0;
 func_80104458(arg0);
 func_80104BC0(arg0,i);
 p=(s32*)func_802304E0(i);
 func_80104980(i,(s32)p,(s32)arg0,(s32)&D_8004AE18);
 func_802D5B40();
 q=p+4; D_8007BF58=(s32)p; ((s32*)&D_8007BF58)[1]=(s32)(p+3);
 { D_80045F88=p[1]; D_80045F84=p[2]+(s32)q;
 n=0;
 if(p[3]>0) do {
   do { type=*q;
   if((u32)(type-4)<0x2f) jtbl_218A50[type-4](q);
   n++; } while (0); q+=D_002188A0[type*2]>>2;
 } while(n<p[3]); }
 return 1;
}
