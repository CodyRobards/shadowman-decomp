typedef struct { u8 pad0[0x54]; u8 cnt; u8 pad1[0x3C]; u16 flag; u16 idx; } S;
extern S *gActor; extern u8 D_80031EB0[]; void apply_weapon_model(s32,u8*);
void func_8027D8F4(void) {
 s32 a; S *g=gActor; u8 *p=D_80031EB0;
 if ((s32)(--g->cnt << 24)<=0) {
  S *h=gActor;
  p=p+h->idx;
  h->cnt=*p;
  if ((s8)gActor->cnt != -1) {
   gActor->idx++;
   if(gActor->flag==0){gActor->flag=1;a=0x24;}
   else {gActor->flag=0;a=0x27;}
   apply_weapon_model(a,p);
  }
 }
}

