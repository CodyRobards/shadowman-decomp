/* identical to _free_p_voice in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK alLink(M2C_UNK, s32);                /* extern */
M2C_UNK alUnlink(M2C_UNK);                     /* extern */

/**
 * Returns a voice to the synth driver: unlinks it from whatever list
 * it is currently on, then links it at the head of the list whose
 * head pointer is at synth+0x14 (the pending-voice list that
 * _collect_p_voices drains after rendering). Called by alSynFreeVoice
 * when a voice is freed without an allocated parameter block, and by
 * func_80111470 when cleaning up a voice.
 */
void _free_p_voice(SynthVoiceLists *synth, void *voice) {
    alUnlink(voice);
    alLink(voice, (s32) &synth->pendingVoice);
}
