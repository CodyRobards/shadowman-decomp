/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK audio_assert_noop(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK D_102150;
extern M2C_UNK D_102154;

/* Synth driver state: head of the client list at +0, current sample count at +0x20. */
typedef struct SynthClient {
    struct SynthClient *next;
    char pad4[0xC];
    s32 samplesLeft;
} SynthClient;

typedef struct {
    SynthClient *firstClient;
    char pad4[0x1C];
    s32 curSamples;
} SynthDriver;

/**
 * Finds the synth client that becomes due soonest: walks the client list
 * from firstClient and keeps the player whose samplesLeft - curSamples
 * is smallest, storing it in *nextClientOut. Returns that player's
 * samplesLeft (for the caller's paramSamples). An empty list trips the
 * audio assert (line 0x133) and the return then reads through NULL+0x10,
 * as in the original.
 */
s32 synth_find_next_client(SynthDriver *synth, SynthClient **nextClientOut) {
    s32 bestDelta;
    SynthClient *player;

    bestDelta = 0x7FFFFFFF;
    if (synth->firstClient == NULL) {
        audio_assert_noop(&D_102150, &D_102154, 0x133);
    }
    *nextClientOut = NULL;
    player = synth->firstClient;
    if (player != NULL) {
        do {
            if ((player->samplesLeft - synth->curSamples) < bestDelta) {
                *nextClientOut = player;
                bestDelta = player->samplesLeft - synth->curSamples;
            }
            player = player->next;
        } while (player != NULL);
    }
    return (*nextClientOut)->samplesLeft;
}
