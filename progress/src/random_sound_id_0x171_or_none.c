s32 random_next();

/**
 * Coin flip for a random sound: returns sound id 0x171 when random_next() is even, or -1 (no sound)
 * when it is odd. One of the random_sound_id_*_or_none helpers the sound triggers call through a
 * table.
 */
s32 random_sound_id_0x171_or_none(void) {
    if (random_next() & 1) {
        return -1;
    }
    return 0x171;
}

