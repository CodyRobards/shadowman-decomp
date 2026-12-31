extern int gFrameBufferIndex;
extern int D_8002C250;
extern int gFrameBufferPtrs[];
extern int gDisplayListCursor;
void func_8021E2EC(void) {
    D_8002C250 = 0x43FF;
    gDisplayListCursor = gFrameBufferPtrs[gFrameBufferIndex];
}

