extern struct { s32 a; s32 *p; u8 pad[0x368]; s32 v; } gScriptQueueState;

s32 func_802D5220(s32 arg0) {
    gScriptQueueState.v = *gScriptQueueState.p;
    return arg0 + 4;
}

