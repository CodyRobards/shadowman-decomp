void *func_801088D4();
extern s32 sendMessage(void *, void *, s32);
extern u8 D_8004DAD4;
extern u8 gSoundState[];
extern u8 gAudioMesgQueue[];
int start_sound_voice(s16 arg0, s8 arg1, s8 arg2, s16 arg3, f32 arg4, u8 arg5)
{
  u8 *rec;
  if ((D_8004DAD4 << 0x18) <= 0)
  {
    return -1;
  }
  if (arg3 < 0xFA0)
  {
    return -1;
  }
  rec = func_801088D4();
  if (rec == NULL)
  {
    return -1;
  }
  *((s32 *) (rec + 0)) = ((!(arg5 & 0xFF)) ? (1) : (2));
  *((s32 *) (rec + 4)) = 5;
  rec[8] = gSoundState[0x128];
  *((s8 *) (rec + 9)) = arg1;
  *((s8 *) (rec + 10)) = arg2;
  *((s16 *) (rec + 12)) = arg0;
  *((s16 *) (rec + 14)) = arg3;
  *((f32 *) (rec + 16)) = arg4;
  sendMessage(gAudioMesgQueue, rec, 1);
  gSoundState[0x128] = (gSoundState[0x128] + 1) & 0x7F;
  D_8004DAD4 -= 1;
  return rec[8];
}


