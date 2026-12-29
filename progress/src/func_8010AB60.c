s32 randomNext();

s32 func_8010AB60(void) {
    if (randomNext() & 1) {
        return -1;
    }
    return 0x171;
}

