typedef struct { u8 unk0; char pad1[0xB]; f32 unkC; f32 unk10; char pad14[0xC]; f32 unk20; f32 unk24; f32 unk28; f32 unk2C; u8 unk30; u8 unk31; u8 unk32; u8 unk33; u8 unk34; u8 unk35; u8 unk36; u8 unk37; } E200E6C;
typedef struct { char pad0[0x14]; f32 unk14; char pad18[0x18]; s32 unk30[2]; s32 unk38[2]; f32 unk40[2]; u8 unk48[2]; s8 unk4A[2]; f32 unk4C[2]; f32 unk54[2]; } S8007DB78;
extern E200E6C *gEffectSets[];
extern S8007DB78 gEffectState;
void init_effect_channel(s32, s32);
void set_effect_channel_flag(s32, s32);
s32 get_effect_index(s32);
s32 get_effect_channel_flag(s32);

/**
 * Steps one effect channel for a frame. Advances its timer (unk40) by the current effect's unk2C times
 * the frame delta (unk14), optionally accumulates and clamps the unk4C/unk54 parameters per the
 * effect's enable/max fields, and when the timer's whole part reaches the effect's duration byte
 * (unk0) re-initialises the channel to the next effect (or restarts it if unk31==1) and resets the
 * timer. The local effectSetOrElapsedFrames first holds the assigned effect-set id, then the converted
 * elapsed timer reused for the duration check. Channels with no set (unk30==-1) are skipped.
 */
void update_effect_channel(s32 channel) {
    E200E6C *effect;
    f32 elapsed;
    s32 effectSetOrElapsedFrames;

    effectSetOrElapsedFrames = gEffectState.unk30[channel];
    if (effectSetOrElapsedFrames != -1) {
        effect = &gEffectSets[effectSetOrElapsedFrames][gEffectState.unk48[channel]];
        gEffectState.unk40[channel] += effect->unk2C * gEffectState.unk14;
        if (effect->unk33) {
            gEffectState.unk4C[channel] += effect->unkC;
        }
        if (effect->unk34) {
            if (gEffectState.unk4C[channel] > effect->unk10) {
                gEffectState.unk4C[channel] = effect->unk10;
            }
        }
        if (effect->unk36) {
            gEffectState.unk54[channel] += effect->unk20;
        }
        if (effect->unk37) {
            if (gEffectState.unk54[channel] > effect->unk24) {
                gEffectState.unk54[channel] = effect->unk24;
            }
        }
        if (gEffectState.unk54[channel] < 0.0f) {
            gEffectState.unk54[channel] = 0.0f;
        }
        if (gEffectState.unk4C[channel] < 0.0f) {
            gEffectState.unk4C[channel] = 0.0f;
        }
        elapsed = gEffectState.unk40[channel];
        if (!(*(f32 *)0x20E310 <= elapsed)) {
            effectSetOrElapsedFrames = (s32)elapsed;
        } else {
            effectSetOrElapsedFrames = (s32)(elapsed - *(f32 *)0x20E310);
effectSetOrElapsedFrames = effectSetOrElapsedFrames | 0x80000000;
        }
        if ((u8)effectSetOrElapsedFrames >= effect->unk0) {
            if (effect->unk30 != 1 && effect->unk31 != 1) {
                if (get_effect_channel_flag(channel) == -1) {
                    init_effect_channel(channel, get_effect_index(channel));
                } else {
                    init_effect_channel(channel, gEffectState.unk4A[channel]);
                }
                set_effect_channel_flag(channel, -1);
            } else if (get_effect_channel_flag(channel) != -1) {
                init_effect_channel(channel, gEffectState.unk4A[channel]);
                set_effect_channel_flag(channel, -1);
            }
            if (effect->unk31 == 1) {
                gEffectState.unk40[channel] = effect->unk28;
            } else {
                gEffectState.unk40[channel] = 0;
            }
        }
    }
}

