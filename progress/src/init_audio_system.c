s32 alHeapInit(void *, void *, s32);
void *mem_block_alloc_zeroed(s32, s32, s32);
void *request_buffer_allocation(s32, s32);
void stream_set_offset(void *, s32);
void audio_manager_init(void *, s32, void *);
void init_sound_player(void *);
void osCreateMesgQueue(void *, void *, s32);

/* Synthesizer config passed to audio_manager_init (ALSynConfig plus fxType). */
typedef struct { s32 maxVVoices; s32 maxPVoices; s32 maxUpdates; s32 maxFXbusses; void *dmaproc; void *heap; s32 outputRate; u8 fxType; } SynConfig;
/* Audio-manager config: output rate, frames per field, max ACMD size. */
typedef struct { s32 outputRate; s32 framesPerField; s32 maxACMDSize; s32 unkC; } AudioManagerConfig;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } SoundEntryA;
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; } SoundEntryB;
/* Sound state: SndConfig header (maxSounds, maxEvents, heap), the embedded
 * sound player at +0xC, bank value/end at +0x60/+0x64, then entry arrays. */
typedef struct { s32 maxSounds; s32 maxEvents; void *heap; u8 player[0x54]; s32 bankValue; s32 bankValueEnd; SoundEntryA entriesA[16]; s32 pad128[2]; SoundEntryB entriesB[32]; } SoundState;
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; u8 pad10[8]; s16 unk18; } MusicState;
typedef struct { f32 channelA; f32 channelB; } AudioVolumes;

extern s32 gAudioBankSize;
extern s32 gAudioBankRomAddress;
extern s32 gAudioHeap;
extern void *D_8004DA80;
extern MusicState gMusicState;
extern void *D_8004DA9C;
extern s8 D_8004DAD4;
extern s32 gAdpcmBookCacheList;
extern SoundState gSoundState;
extern s32 gAudioMesgQueueBuffer;
extern AudioVolumes gAudioVolumes;
extern s16 D_8004DF18;
extern s32 gAudioMesgQueue;

/**
 * One-time boot-time audio initialisation: creates the audio heap and message queue, resets the music
 * and sound states, sets both volume channels from the ROM default, starts the audio manager at 22050
 * Hz (0x5622, one frame per field, 0x600 max ACMD size), loads the audio bank, and initialises the
 * embedded sound player with 16 sounds and 0x60 events on the audio heap.
 */
void init_audio_system(void) {
    SynConfig synConfig;
    u8 unused[0x28];
    AudioManagerConfig audioConfig;
    s32 index;
    f32 defaultVolume;
    void *audioBankBuffer;
    void **bankHeader;
    s32 bankValue;

    alHeapInit(&gAudioHeap, mem_block_alloc_zeroed(0x16C00, 3, 0), 0x16C00);
    osCreateMesgQueue(&gAudioMesgQueue, &gAudioMesgQueueBuffer, 0x20);
    D_8004DF18 = -1;
    gMusicState.unk0 = 0;
    gMusicState.unkC = 0;
    gMusicState.unk8 = 0;
    gMusicState.unk18 = -1;
    /* Default volume constant at ROM address 0x100580 (absolute, as in the original). */
    defaultVolume = *(f32 *)0x100580;
    gAudioVolumes.channelA = defaultVolume;
    gAudioVolumes.channelB = defaultVolume;
    for (index = 15; index >= 0; index--) {
        gSoundState.entriesA[index].unk0 = 0;
    }
    for (index = 31; index >= 0; index--) {
        gSoundState.entriesB[index].unk0 = 0;
    }
    synConfig.maxVVoices = 0x10;
    synConfig.maxPVoices = 0x10;
    synConfig.maxUpdates = 0x80;
    synConfig.dmaproc = 0;
    synConfig.fxType = 0;
    synConfig.heap = &gAudioHeap;
    audioConfig.outputRate = 0x5622;
    audioConfig.framesPerField = 1;
    audioConfig.maxACMDSize = 0x600;
    audio_manager_init(&synConfig, 0x7A, &audioConfig);
    gAdpcmBookCacheList = 0;
    audioBankBuffer = request_buffer_allocation(gAudioBankSize, 0);
    stream_set_offset(audioBankBuffer, gAudioBankRomAddress);
    bankHeader = *(void ***)((u8 *)audioBankBuffer + 4);
    bankValue = *(s32 *)((u8 *)bankHeader[1] + 0xC);
    D_8004DA80 = bankHeader;
    gSoundState.maxSounds = 0x10;
    gSoundState.maxEvents = 0x60;
    gSoundState.heap = &gAudioHeap;
    gSoundState.bankValue = bankValue;
    gSoundState.bankValueEnd = bankValue + 0x10;
    init_sound_player(gSoundState.player);
    D_8004DA9C = request_buffer_allocation(0x9A800, 0);
    D_8004DAD4 = 0xF;
}
