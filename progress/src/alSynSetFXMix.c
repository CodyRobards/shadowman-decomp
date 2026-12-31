void *__alloc_param(void);

/**
 * Nintendo AL audio-library call: sets a voice's FX mix. If the voice's internal struct (at voice+8)
 * exists, allocates a parameter block and fills it with the summed base value (driver+0x1C plus
 * internal+0xD8) at +4, type 0x10 at +8, the mix value at +0xC (absolute value of the signed-byte
 * fxMix, else fxMix & 0xFF), and 0 at +0; then dispatches command 3 through the handler at
 * internal+0xC (+8 function pointer) with the parameter block.
 */
void alSynSetFXMix(char *driver, char *voice, s32 fxMix) {
    char *param;
    s32 mixValue;
    s32 fxMixValue = fxMix;

    if (*(char **)(voice + 8) != NULL) {
        param = __alloc_param();
        if (param != NULL) {
            *(s32 *)(param + 4) = *(s32 *)(driver + 0x1C) + *(s32 *)(*(char **)(voice + 8) + 0xD8);
            *(s16 *)(param + 8) = 0x10;
            if ((s8)fxMixValue < 0) {
                mixValue = -(s8)fxMixValue;
            } else {
                mixValue = fxMixValue & 0xFF;
            }
            *(s32 *)(param + 0xC) = mixValue;
            *(s32 *)(param + 0) = 0;
            {
                char *a0 = *(char **)(*(char **)(voice + 8) + 0xC);
                void (*fn)(void *, s32, void *) = *(void (**)(void *, s32, void *))(a0 + 8);
                fn(a0, 3, param);
            }
        }
    }
}
