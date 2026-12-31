/**
 * Picks a sound id at random: returns 0x16F when randomNext()'s low bit is set, otherwise -1 for no
 * sound. Called through a sound table rather than directly.
 */
u32 randomNext(void); s32 random_sound_id_0x16f_or_none(void){if(randomNext()&1)return 0x16F;return -1;}
