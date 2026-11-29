s32 func_801043F8(s32,s32,s32); extern void *D_8005E9F0;
typedef struct { s32 unk0[6]; } Obj;
void func_8023325C(void) {
 Obj *obj = D_8005E9F0;
 s16 h; s32 len, i;
 if (*(s32 *)((char *)obj+0x18)) return;
 h=*(s16 *)((char *)obj+0x20); len=h+7; if(len<0) len=h+14;
 *(s32 *)((char *)obj+0x18)=func_801043F8(len>>3,2,0);
 i=0;
 for(;;) {
   h=*(s16 *)((char *)obj+0x20); len=h+7; if(len<0) len=h+14;
   len >>=3; if(i>=len) break;
   ((u8 *)*(void **)((char *)obj+0x18))[i]=255;
   ++i;
 }
}
