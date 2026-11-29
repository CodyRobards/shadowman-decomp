typedef struct { char pad[0xC]; s8 f; } S;
extern int D_8005E90C; extern char D_8006A710[];
s8 func_8023646C(s32); s32 func_8023648C(s32);
void func_802420E0(s32 arg0) {
 s32 *p; u8 t2; s32 t0,t1,v,idx; s8 t; u16 temp;
 t0=func_8023648C(arg0)-1; temp=t0&0xFFFF; v=t0;
 do { if(temp!=0xFFFF) { do {
  t=func_8023646C(arg0); t2=t&0xFF;
  ((S *)(D_8006A710+t2))->f=func_8023646C(arg0);
  idx=t2*16;
  do { t1=v-1; v=t1; } while(0);
  p=(s32 *)(idx+D_8005E90C); *p|=0x800000;
 } while((t1&0xFFFF)!=0xFFFF); } } while(0);
}
