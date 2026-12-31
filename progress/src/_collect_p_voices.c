/* identical to _collect_p_voices in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
/* identical to _collect_p_voices in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
/* identical to _collect_p_voices in V-RALLY (matched), with its names changed by decompdecomp */
/* identical to func_8008EC30 in V-RALLY (matched), with its names changed by decompdecomp */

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



s32 alLink();
s32 alUnlink();

/**
 * Moves every voice queued on the synth driver during rendering onto
 * the synth's collected-voices list. Repeatedly unlinks the pending
 * voice at synth+0x14 (alUnlink advances that head to the next queued
 * voice) and links it at the head of the list at synth+4, until no
 * pending voices remain. Called by run_synth_frame after rendering
 * a frame of audio.
 */
void _collect_p_voices(SynthVoiceLists *synth) {
    void *voice;

    voice = synth->pendingVoice;
    if (voice != 0) {
        do {
            alUnlink(voice);
            alLink(voice, &synth->voices);
            voice = synth->pendingVoice;
        } while (voice != 0);
    }
}
