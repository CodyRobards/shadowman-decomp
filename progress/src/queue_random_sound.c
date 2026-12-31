s32 sound_effect_suppression_active(void);
s32 random_next(void);
void queue_sound(s32, s32, s32);

/**
 * If sound/effect triggers are not suppressed (sound_effect_suppression_active() == 0), queue one of
 * three sounds (ids 0x1A, 0x1B, 0x1C, chosen by random_next() % 3) with queue_sound args 0x3F and
 * 0x7FFF.
 */
void queue_random_sound(void) {
    s32 choice;
    if (sound_effect_suppression_active() == 0) {
        s32 randomValue = random_next();
        choice = randomValue - (randomValue / 3) * 3;
        switch (choice) {
        case 0:
            queue_sound(0x1A, 0x3F, 0x7FFF);
            break;
        case 1:
            queue_sound(0x1B, 0x3F, 0x7FFF);
            break;
        case 2:
            queue_sound(0x1C, 0x3F, 0x7FFF);
            break;
        }
    }
}

