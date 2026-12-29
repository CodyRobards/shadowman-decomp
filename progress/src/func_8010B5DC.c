typedef struct { f32 x,y,z; } Vec3;
typedef struct { u8 pad[0x30]; f32 f30; f32 f34; f32 f38; u8 pad2[0x6C-0x3C]; } Ent;
extern Ent gWeaponInfo[];
extern u8 *gBody;
extern u8 *gActor;
extern struct { u8 p[0x78]; s32 f78; f32 f7C; f32 f80; f32 f84; u8 p2[4]; u8 *f8C; u8 *f90; } gSweepState;
s32 trace_collision(Vec3 *, Vec3 *, f32);
s32 func_8010B74C(void);
s32 func_8010B5DC(void) {
 Vec3 a,b;
 f32 t, threshold;
 a=*(Vec3 *)(gBody+0x24);
 a.y += gWeaponInfo[gActor[0x40]].f38;
 b.x=a.x;
 b.y=*(f32 *)(gBody+0x28)-*(f32 *)0x101F58;
 b.z=a.z;
 *(f32 *)(gBody+0x10)-=*(f32 *)0x101F5C;
 trace_collision(&a,&b,1.0f);
 if(gSweepState.f78) {
  *(s32 *)(gActor+0xDC)=*(s32 *)(gSweepState.f8C+0x1C)+*(u16 *)(gSweepState.f90+8)*0x10;
  *(f32 *)(gActor+0xD8)=gSweepState.f84;
  *(s16 *)(gActor+0xE0)=gSweepState.f90[2];
  *(s32 *)(gActor+0x44)|=0x40000;
 }
 t=gWeaponInfo[gActor[0x40]].f30;
 threshold=gSweepState.f84;
 if((*(f32 *)(gBody+0x28)+*(f32 *)(gBody+0x10)-t)<threshold) {
  *(f32 *)(gBody+0x10)=0.0f;
  *(f32 *)(gBody+0x28)=threshold+t;
  return 1;
 }
 return 0;
}
