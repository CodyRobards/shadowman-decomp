typedef struct { f32 x,y,z; } Vec;
typedef struct { u8 pad0[0x40]; u8 unk40; u8 pad41[3]; s32 unk44; u8 pad48[7]; s8 unk4F; u8 pad50[0x1C]; f32 unk6C; Vec unk70; } Actor;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x30]; f32 unk30; u8 pad34[0x38]; } Weapon;
extern void commit_actor_attack(); extern void func_802753F0(void); extern void record_actor_aim_points(Vec,Vec,f32);
extern Weapon gWeaponInfo[]; extern Camera *gBody; extern Vec gCamera[]; extern Vec gAimOrigin,D_8007AFD0; extern Actor *gActor; extern f32 D_8007B0A4;
s32 func_8026FB38(s32 arg0) {
 if (gActor->unk4F >= 2) return 0;
 if (gActor->unk4F < 2) {
  D_8007B0A4=gActor->unk6C;
  if (gActor->unk6C != *(f32*)0x213F1C) { gActor->unk6C=*(f32*)0x213F1C; gActor->unk44 &= ~0x400; }
  if (D_8007B0A4 != 0.0f) {
   D_8007AFD0.x=gCamera[3].x; D_8007AFD0.y=gCamera[3].y+*(f32*)0x213F20; D_8007AFD0.z=gCamera[3].z;
   gAimOrigin.x=gBody->pos.x; gAimOrigin.y=gBody->pos.y+gWeaponInfo[gActor->unk40].unk30+*(f32*)0x213F24; gAimOrigin.z=gBody->pos.z;
   record_actor_aim_points(gAimOrigin,D_8007AFD0,*(f32*)0x213F28); return 0;
  }
  gActor->unk4F=0; gActor->unk70.x=gCamera[3].x; gActor->unk70.y=gCamera[3].y; gActor->unk70.z=gCamera[3].z;
  commit_actor_attack(arg0&0xFF); func_802753F0(); return 1;
 } return 0;
}
