/* identical to __alloc_param in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gSynthDriver;

/**
 * Takes a parameter-update record off the synthesizer driver's free list
 * (the list head at gSynthDriver+0x2C) for scheduling a voice change:
 * unlinks the head record, clears its link, and returns it -- or NULL
 * when the free list is empty. Callers (the alSynSet* voice setters)
 * fill in delta/type/data and queue it on a filter.
 */
SynthParamRecord *__alloc_param(void) {
    SynthParamRecord *freeHead;
    SynthParamRecord *param;

    freeHead = M2C_FIELD(gSynthDriver, SynthParamRecord **, 0x2C);
    param = NULL;
    if (freeHead != NULL) {
        param = freeHead;
        M2C_FIELD(gSynthDriver, SynthParamRecord **, 0x2C) = param->next;
        param->next = NULL;
    }
    return param;
}
