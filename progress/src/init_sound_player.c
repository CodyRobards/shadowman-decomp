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

void init_sound_player(SndPlayer *sndp, SndConfig *c) {
    SndState *state;
    void *ptr;
    SndEvent evt;
    u32 i;

    sndp->maxSounds = c->maxSounds;
    sndp->target = -1;
    sndp->frameTime = 16000;
    state = alloc_from_heap(0, 0, c->heap, 1, c->maxSounds * sizeof(SndState));
    sndp->sndState = state;
    for (i = 0; i < c->maxSounds; i++) {
        state[i].sound = NULL;
    }
    ptr = alloc_from_heap(0, 0, c->heap, 1, c->maxEvents * 0x1C);
    alEvtqNew(sndp->evtq, ptr, c->maxEvents);
    sndp->drvr = gSynthDriver;
    sndp->node.next = NULL;
    sndp->node.handler = D_10F6CC;
    sndp->node.clientData = sndp;
    alSynAddPlayer(sndp->drvr, sndp);
    evt.type = 5;
    queue_timed_event(sndp->evtq, &evt, sndp->frameTime);
    sndp->nextDelta = alEvtqNextEvent(sndp->evtq, &sndp->nextEvent);
}

