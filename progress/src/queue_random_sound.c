s32 func_80108B30(void);
s32 randomNext(void);
void queue_sound(s32, s32, s32);

void queue_random_sound(void) {
    s32 r;
    if (func_80108B30() == 0) {
        s32 x = randomNext();
        r = x - (x / 3) * 3;
        switch (r) {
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

