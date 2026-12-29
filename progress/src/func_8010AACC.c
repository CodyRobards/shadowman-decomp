s32 randomNext();

s16 func_8010AACC(s16 arg0) {
    if (randomNext() & 1) {
        return arg0;
    }
    return -1;
}

