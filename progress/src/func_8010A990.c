extern s32 randomNext(void);
s16 func_8010A990(s16 arg0) { s32 x=randomNext(); if (x == (x / 6) * 6) return arg0; return -1; }
