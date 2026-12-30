typedef struct {
    void *next;
    void *clientData;
    void *handler;
} SndNode;

typedef struct {
    u8 pad0[0x1C];
    void *sound;
    u8 pad20[0x10];
} SndState;

typedef struct {
    s16 type;
    u8 pad[0xE];
} SndEvent;

typedef struct {
    SndNode node;
    u8 padC[8];
    u8 evtq[0x14];
    SndEvent nextEvent;
    void *drvr;
    s32 target;
    SndState *sndState;
    u32 maxSounds;
    s32 frameTime;
    s32 nextDelta;
} SndPlayer;

typedef struct {
    u32 maxSounds;
    s32 maxEvents;
    void *heap;
} SndConfig;

void *alloc_from_heap(s32, s32, void *, s32, s32);
void alEvtqNew(void *, void *, s32);
void alSynAddPlayer(void *, void *);
void queue_timed_event(void *, SndEvent *, s32);
s32 alEvtqNextEvent(void *, SndEvent *);
extern void *gSynthDriver;
extern void D_10F6CC(void);

/**
 * Initialises the sound player: allocates and clears its per-sound states and event queue on the
 * supplied heap, registers the player (with its frame-event handler) with the synth driver, queues the
 * first type-5 frame event after frameTime, and fetches the next event delta. Called once at boot from
 * init_audio_system with 16 sounds and 0x60 events.
 */
void init_sound_player(SndPlayer *player, SndConfig *config) {
    SndState *soundStates;
    void *eventBuffer;
    SndEvent frameEvent;
    u32 index;

    player->maxSounds = config->maxSounds;
    player->target = -1;
    player->frameTime = 16000;
    soundStates = alloc_from_heap(0, 0, config->heap, 1, config->maxSounds * sizeof(SndState));
    player->sndState = soundStates;
    for (index = 0; index < config->maxSounds; index++) {
        soundStates[index].sound = NULL;
    }
    eventBuffer = alloc_from_heap(0, 0, config->heap, 1, config->maxEvents * 0x1C);
    alEvtqNew(player->evtq, eventBuffer, config->maxEvents);
    player->drvr = gSynthDriver;
    player->node.next = NULL;
    player->node.handler = D_10F6CC;
    player->node.clientData = player;
    alSynAddPlayer(player->drvr, player);
    frameEvent.type = 5;
    queue_timed_event(player->evtq, &frameEvent, player->frameTime);
    player->nextDelta = alEvtqNextEvent(player->evtq, &player->nextEvent);
}

