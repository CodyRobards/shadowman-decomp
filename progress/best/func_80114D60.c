extern s8 D_8004EE30;
extern s32 D_8007E680;
extern s32 func_80115764(void);
extern s32 func_80114F90(s32,s32);
extern s32 __osSiRawStartDma(s32, s32 *);
extern s32 func_80116D80(s32,s32,s32);
extern s32 func_80115528(s32 *);
extern u32 func_802DCE50(s32,s32);
extern void func_801157D0(void);
u32 func_80114D60(s32 arg0_in,s32 arg1,s32 arg2,u8 *arg3) {
  s32 arg0;
  s32 key;
short __repair_constant = 2;

 u8 frame[40];
 s32 retry;
 u32 result=0;
 s32 pifStatus;
 
 s32 *src;
 s32 *dst;
  arg0 = arg0_in;
 func_80115764();
 retry = __repair_constant;
 D_8004EE30=__repair_constant;
 { func_80114F90(arg1,arg2&0xffff); }
 __osSiRawStartDma(1,&D_8007E680);
 key = arg0;
 { func_80116D80(key,0,1); }
 do {
  __osSiRawStartDma(0,&D_8007E680);
  func_80116D80(key,0,1);
  src=&D_8007E680;
  do { for(arg2=0;arg2<arg1;arg2++) src++; } while (0);
  dst=(s32 *)frame;
  {
   s32 *end=src+8;
   do { dst += 4; do { dst[-4]=src[0]; dst[-3]=src[1]; dst[-2]=src[2]; dst[-1]=src[3]; } while (0); src+=4;  } while(src!=end);
  }
  result=(u32)(frame[2]&0xc0)>>4;
  if(result) result=1;
  else if((func_80115528((s32 *)frame)&0xff)!=frame[38]) {
   result=func_802DCE50(key,arg1);
   if(result==0) result=4;
  } else {
   s32 i_a1;
   for(i_a1=0;i_a1<32;i_a1++) arg3[i_a1]=frame[i_a1*1+6];
  }
  if(result==4) retry--;
 } while(result==4 && retry>=0);
 func_801157D0();
 return (u32) dst;
}
