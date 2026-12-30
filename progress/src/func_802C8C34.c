extern char gCameraMatrix[];
extern short gBeamVoicePlayer1;
extern short D_80075F5C;
s32 setMem();
s32 set_slot_actor();
s32 decrement_actor_instance_count();
s32 func_802C8A48();
extern char D_218584[];
extern s32 gCameraSnapFrames;
extern s32 D_80030E34;
extern s32 D_80030E3C;
extern char gCameraTransform[];
extern char D_80075F58[];
typedef struct { f32 x; s32 y; s32 z; } Vec3Raw;
void func_802C8C34(void)
{
  Vec3Raw sp10;
  u8 sp20[0x10];
  f32 sp30[3];
  f32 temp_ft1;
  f32 temp_ft1f;
  void *temp_v0;
  char *p;
  sp10 = *((Vec3Raw *) D_218584);
  setMem(sp20, 0, 0xC);
  gCameraSnapFrames = 2;
  D_80030E34 = D_80030E3C;
  set_slot_actor(-1, 1);
  decrement_actor_instance_count(0x17);
  p = D_80075F58;
  *((s16 *) (p + 10)) = -1;
  *((s16 *) (p + 6)) = -1;
  temp_v0 = ((char *)&gCameraMatrix);
  p = (char *) (&sp10);
  temp_ft1f = *((f32 *) (p + 4));
  temp_ft1 = *((f32 *) (p + 8));
  sp30[0] = ((sp10.x * (*((f32 *) temp_v0))) + (temp_ft1f * (*((f32 *) (((char *) temp_v0) + 4))))) + (temp_ft1 * (*((f32 *) (((char *) temp_v0) + 8))));
  sp30[1] = ((sp10.x * (*((f32 *) (((char *) temp_v0) + 0xC)))) + (temp_ft1f * (*((f32 *) (((char *) temp_v0) + 0x10))))) + (temp_ft1 * (*((f32 *) (((char *) temp_v0) + 0x14))));
  sp30[2] = ((sp10.x * (*((f32 *) (((char *) temp_v0) + 0x18)))) + (temp_ft1f * (*((f32 *) (((char *) temp_v0) + 0x1C))))) + (temp_ft1 * (*((f32 *) (((char *) temp_v0) + 0x20))));
  func_802C8A48();
}

