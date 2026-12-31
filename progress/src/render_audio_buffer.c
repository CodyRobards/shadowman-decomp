void update_sound_player();
void decrement_adpcm_book_cache_counts();
void retire_old_audio_dma_buffers();
s32 get_dram_physical_address(s32);
void receive_message(void *, s32, s32);
void start_ai_dma_transfer(s32, s32);
s32 run_synth_frame(s32, s32 *, s32, s16);
void send_message(void *, void *, s32);
void osWritebackDCacheAll(void *, s32);
s32 func_8010B164();
extern s32 gAudioAcmdBufferIndex;
extern s32 gAudioManagerInfos[];
extern u16 gAudioFrameSampleCountLowHalf;
extern u8 gRspTaskQueue[];
extern u8 gAudioTaskDoneQueue[];

/**
 * Renders one audio frame into currentFrameBuffer: starts AI DMA playback of the previous buffer if
 * there is one, runs the synth frame into the alternate acmd buffer, and if any commands were produced
 * fills the audio task's data_ptr/data_size and posts it to gRspTaskQueue. Returns currentFrameBuffer
 * (as s32, for the caller) or 0 if the synth produced no commands.
 */
s32 render_audio_buffer(s32 *currentFrameBuffer, s32 *previousFrameBuffer)
{
  s32 acmdCommandCount;
  s32 physicalOutputBuffer;
  s32 acmdEnd;
  s32 *audioTask;

  update_sound_player();
  if (previousFrameBuffer != NULL)
  {
    receive_message(gAudioTaskDoneQueue, 0, 1);
    start_ai_dma_transfer(previousFrameBuffer[0], ((s16 *)previousFrameBuffer)[2] * 4);
  }
  decrement_adpcm_book_cache_counts();
  retire_old_audio_dma_buffers();
  physicalOutputBuffer = get_dram_physical_address(currentFrameBuffer[0]);
  ((u16 *)currentFrameBuffer)[2] = gAudioFrameSampleCountLowHalf;
  acmdEnd = run_synth_frame(gAudioManagerInfos[gAudioAcmdBufferIndex], &acmdCommandCount, physicalOutputBuffer, (s16)gAudioFrameSampleCountLowHalf);
  if (acmdCommandCount == 0) {
        return 0;
    }
audioTask = (s32 *)currentFrameBuffer[2];
audioTask[0xC] = gAudioManagerInfos[gAudioAcmdBufferIndex];
((s32 *)currentFrameBuffer[2])[0xD] = ((acmdEnd - gAudioManagerInfos[gAudioAcmdBufferIndex]) >> 3) * 8;
currentFrameBuffer[6] = 1;
osWritebackDCacheAll(audioTask, acmdEnd);
send_message(gRspTaskQueue, (char *)currentFrameBuffer + 8, 1);
gAudioAcmdBufferIndex ^= 1;
return (s32)currentFrameBuffer;
}

