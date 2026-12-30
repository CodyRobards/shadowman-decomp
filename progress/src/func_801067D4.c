s32 memBlockFree(s32);
s32 receiveMessage(s32 *, s32 *, s32);
s32 sendMessage(s32 *, void *, s32);
s32 osCreateMesgQueue(s32 *, s32 *, s32);
extern s32 gTlbPageManagerQueue;
void func_801067D4(s32 arg0)
{
  s32 sp10[6];
  s32 sp28[3];
  s32 sp38[2];
  osCreateMesgQueue(sp10, sp38, 1);
  *((s16 *) (&sp28[0])) = 2;
  sp28[1] = arg0;
  sp28[2] = (s32) sp10;
  sendMessage(&gTlbPageManagerQueue, sp28, 1);
  receiveMessage(sp10, &sp38[1], 1);
  memBlockFree(sp38[1]);
}


