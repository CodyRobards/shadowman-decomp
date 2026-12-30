void update_sound_player();
void func_80108CDC();
void func_8010B354();
s32 get_dram_physical_address(s32);
void receiveMessage(void *, s32, s32);
void func_80113EA0(s32, s32);
s32 run_synth_frame(s32, s32 *, s32, s16);
void sendMessage(void *, void *, s32);
void osWritebackDCacheAll(void *, s32);
s32 func_8010B164();
extern s32 D_8001FE04;
extern s32 gAudioManagerInfos[];
extern u16 D_8004E062;
extern u8 D_8004AECC[];
extern u8 D_8004EB10[];

s32 render_audio_buffer(s32 *arg0, s32 *arg1)
{
  s32 sp10;
  s32 temp;
  s32 end;
  s32 *blk;

  update_sound_player();
  if (arg1 != NULL)
  {
    receiveMessage(D_8004EB10, 0, 1);
    func_80113EA0(arg1[0], ((s16 *)arg1)[2] * 4);
  }
  func_80108CDC();
  func_8010B354();
  temp = get_dram_physical_address(arg0[0]);
  ((u16 *)arg0)[2] = D_8004E062;
  end = run_synth_frame(gAudioManagerInfos[D_8001FE04], &sp10, temp, (s16)D_8004E062);
  if (sp10 == 0) {
        return 0;
    }
blk = (s32 *)arg0[2];
blk[0xC] = gAudioManagerInfos[D_8001FE04];
((s32 *)arg0[2])[0xD] = ((end - gAudioManagerInfos[D_8001FE04]) >> 3) * 8;
arg0[6] = 1;
osWritebackDCacheAll(blk, end);
sendMessage(D_8004AECC, (char *)arg0 + 8, 1);
D_8001FE04 ^= 1;
return (s32)arg0;
}

