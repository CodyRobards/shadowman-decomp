extern s32 func_80108B30();
extern struct { s32 pad[4]; s32 state; s32 pad2[10]; s32 f3c; } gScriptBusyFlags;

void clear_busy_flag4_when_ready(void) {
    if (gScriptBusyFlags.state == 1 && gScriptBusyFlags.f3c == -1 && func_80108B30() == 0) {
        gScriptBusyFlags.state = 0;
    }
}

