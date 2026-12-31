typedef struct ALLink_s
{
  struct ALLink_s *next;
  struct ALLink_s *prev;
} ALLink;
typedef struct 
{
  ALLink node;
  s32 startAddr;
  u32 lastFrame;
  char *ptr;
} AMDMABuffer;
typedef struct 
{
  u32 type;
  u32 flags;
  u64 *ucode_boot;
  u32 ucode_boot_size;
  u64 *ucode;
  u32 ucode_size;
  u64 *ucode_data;
  u32 ucode_data_size;
  u64 *dram_stack;
  u32 dram_stack_size;
  u64 *output_buff;
  u64 *output_buff_size;
  u64 *data_ptr;
  u32 data_size;
  u64 *yield_data_ptr;
  u32 yield_data_size;
} OSTaskT;
typedef struct 
{
  void *acmd[2];
  s16 *data;
  s32 unkC;
  OSTaskT *task;
  s32 unk14;
  void *mq;
} AMInfo;
typedef struct 
{
  s32 maxVVoices;
  s32 maxPVoices;
  s32 maxUpdates;
  s32 maxFXbusses;
  void *dmaproc;
  void *heap;
  s32 outputRate;
} ALSynConfigT;
typedef struct 
{
  u32 outputRate;
  u32 framesPerField;
  u32 maxACMDSize;
} amConfigT;
void alLink(ALLink *, ALLink *);
void *alloc_from_heap(s32, s32, void *, s32, s32);
void init_audio_synth_once(void *, ALSynConfigT *);
s32 set_audio_dac_rate(u32);
void create_thread(void *, s32, s32, s32);
void send_message(void *, s32, s32);
void osCreateMesgQueue(void *, void *, s32);
extern char D_10AF18[];
extern char D_10B31C[];
extern u64 D_80046560[];
extern u64 D_80046630[];
extern char D_080046630[];
extern u64 D_80049970[];
extern s32 gAudioFrameSampleCount;
extern s32 gAudioMaxAcmdSize;
extern AMInfo gAudioManagerInfos[];
extern char D_8004E0CC[];
extern volatile u8 gAmDmaState[];
extern AMDMABuffer gAudioDmaBuffers[];
extern char D_8004E5E0[];
extern char D_8004E608[];
extern char gAmDmaIoMsgQueue[];
extern char gAudioThreadQueue[];
extern char gAudioTaskDoneQueue[];
extern char D_8004EB28[];
/**
 * Initialises the N64 audio manager: sets the DAC rate from the requested output rate, sizes and
 * 16-aligns the per-field audio buffer (framesPerField * outputRate), links a pool of 60 DMA buffers,
 * allocates the audio-command and data buffers plus the three AMInfo tasks carrying the audio
 * microcode, creates the 10/10/60-entry message queues, starts the audio thread and posts it message
 * 4. Called once at audio start-up with the synthesizer config and a config holding outputRate,
 * framesPerField and maxACMDSize.
 */
void audio_manager_init(ALSynConfigT *synConfig, s32 priority, amConfigT *audioConfig)
{
  s32 index;
  f32 frameSamples;
  gAmDmaState[0] = 0;
  synConfig->dmaproc = D_10B31C;
  __repair_rows: {
    synConfig->outputRate = set_audio_dac_rate(audioConfig->outputRate);
    {
      s32 fpf = audioConfig->framesPerField;
      f64 d = fpf;
      if (fpf < 0)
      {
        d += *((f64 *) 0x100790);
      }
      frameSamples = (((f32) d) * ((f32) synConfig->outputRate)) * (*((f32 *) 0x100798));
    }
    gAudioFrameSampleCount = (s32) frameSamples;
    if (((f32) gAudioFrameSampleCount) < frameSamples)
    {
      if (1)
      {
        gAudioFrameSampleCount++;
      }
    }
    if (gAudioFrameSampleCount & 0xF)
    {
      gAudioFrameSampleCount = (gAudioFrameSampleCount & (~0xF)) + 0x10;
    }
    init_audio_synth_once(D_8004E0CC, synConfig);
    gAudioDmaBuffers[0].node.prev = 0; gAudioDmaBuffers[0].node.next = 0;
    for (index = 0; index < 0x3B; index++)
    {
      alLink(&gAudioDmaBuffers[index + 1].node, &gAudioDmaBuffers[index].node);
      gAudioDmaBuffers[index].ptr = alloc_from_heap(0, 0, synConfig->heap, 1, 0x300);
    }

  }
if (0) goto __repair_rows;
  gAudioDmaBuffers[index].ptr = alloc_from_heap(0, 0, synConfig->heap, 1, 0x300); for (index = 0; index < 2; index++) { gAudioManagerInfos[0].acmd[index] = alloc_from_heap(0, 0, synConfig->heap, 1, audioConfig->maxACMDSize * 8); } gAudioMaxAcmdSize = audioConfig->maxACMDSize; for (index = 0; index < 3; index++) { gAudioManagerInfos[index].data = alloc_from_heap(0, 0, synConfig->heap, 1, gAudioFrameSampleCount * 4); gAudioManagerInfos[index].mq = gAudioTaskDoneQueue; gAudioManagerInfos[index].unk14 = 0; gAudioManagerInfos[index].task = alloc_from_heap(0, 0, synConfig->heap, 1, 0x40); gAudioManagerInfos[index].task->type = 2; gAudioManagerInfos[index].task->ucode_boot = D_80046560; gAudioManagerInfos[index].task->ucode_boot_size = ((u32) (D_8004E5E0 - 0x7FB0)) - ((u32) D_80046560); gAudioManagerInfos[index].task->flags = 0; gAudioManagerInfos[index].task->ucode = D_80046630; gAudioManagerInfos[index].task->ucode_size = 0x1000; gAudioManagerInfos[index].task->ucode_data = D_80049970; gAudioManagerInfos[index].task->ucode_data_size = 0x800; gAudioManagerInfos[index].task->yield_data_ptr = 0; gAudioManagerInfos[index].task->yield_data_size = 0; gAudioManagerInfos[index].task->dram_stack = 0; gAudioManagerInfos[index].task->dram_stack_size = 0; gAudioManagerInfos[index].task->output_buff = 0; gAudioManagerInfos[index].task->output_buff_size = 0; } osCreateMesgQueue(gAudioThreadQueue, D_8004E5E0, 0xA); 
  osCreateMesgQueue(gAudioTaskDoneQueue, D_8004E608, 0xA);
  osCreateMesgQueue(gAmDmaIoMsgQueue, D_8004EB28, 0x3C);
  create_thread(D_10AF18, 0x200, 0x7A, 0xA);
  send_message(gAudioThreadQueue, 4, 1);
}


