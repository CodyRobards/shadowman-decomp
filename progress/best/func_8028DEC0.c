s32 func_80113AD0(void); s32 func_802776D8(u8, void*); extern s32 D_80036944; extern void *D_8007AFF8;
void func_8028DEC0(void) {
 void *p; s32 n; s16 *list; s32 idx; s32 id; void *entry; f32 x,y,z;
 p=D_8007AFF8; n=*(s32*)((u8*)p+0xC); *(s16*)((u8*)p+0x96)=1;
 if(n) {
   idx=(u32)func_80113AD0() % (u32)*(u16*)((u8*)D_8007AFF8+0x94);
   list = (void *)((s16*)n); list = (void *)((char *)list + (s32)(((idx<<16)>>15)));
   id=*list; do { do { do { do { entry=(u8*)D_80036944 + id*0x34; } while (0); } while (0); } while (0); } while (0);
   x=*(f32*)((u8*)entry+4); *(f32*)((u8*)D_8007AFF8+0xB0)=x;
   y=*(f32*)((u8*)entry+8); *(u16*)((u8*)D_8007AFF8+0x90)=*list;
   *(f32*)((u8*)D_8007AFF8+0xB4)=y;
   z=*(f32*)((u8*)entry+0xC);
   *(s16*)((u8*)D_8007AFF8+0xA2)=0x1E;
   *(s16*)((u8*)D_8007AFF8+0x9E)=0; *(s16*)((u8*)D_8007AFF8+0x92)=0;
   *(f32*)((u8*)D_8007AFF8+0x70)=*(f32*)((u8*)D_8007AFF8+0xB0);
   *(f32*)((u8*)D_8007AFF8+0xB8)=z;
   *(f32*)((u8*)D_8007AFF8+0x74)=*(f32*)((u8*)D_8007AFF8+0xB4);
   *(f32*)((u8*)D_8007AFF8+0xD0)=*(f32*)0x2154F4;
   *(s32*)((u8*)D_8007AFF8+0x44)=*(s32*)((u8*)D_8007AFF8+0x44)&~0x40;
   *(f32*)((u8*)D_8007AFF8+0x78)=z;
   func_802776D8(*(u8*)((u8*)D_8007AFF8+0x3B),D_8007AFF8);
   *(s16*)((u8*)D_8007AFF8+0x9E)=1;
 }
}
