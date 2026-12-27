#include "common.h"

typedef struct { u8 data[0x30]; } ALSoundState;
typedef struct { u8 pad0[0x14]; u8 evtq[0x28]; s32 target; ALSoundState *sndState; } ALSndPlayer;
typedef struct { s16 type; ALSoundState *state; f32 pitch; s32 pad; } ALSndpEvent;
void func_8010F9A4(void *evtq, void *evt, s32 delta);

void alSndpSetPitch(ALSndPlayer *sndp, f32 pitch) {
    ALSndpEvent evt;
    ALSoundState *sState = sndp->sndState;

    evt.type = 4;
    evt.state = &sState[sndp->target];
    evt.pitch = pitch;
    func_8010F9A4(sndp->evtq, &evt, 0);
}
