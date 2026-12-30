typedef struct { u8 b[8]; } Ent;
extern u8 gControllerCount[];
#define gControllerCount gControllerCount[0]
extern u8 gPifCommandType;
extern Ent gPifReadBuffer[];
void prepare_pif_controller_read(u8 arg0) {
    Ent e;
    Ent *p;
    s32 i;

    gPifCommandType = arg0;
    p = gPifReadBuffer;
    ((s32 *)p)[15] = 1;
    e.b[0] = 0xFF;
    e.b[1] = 1;
    e.b[2] = 3;
    e.b[3] = arg0;
    e.b[4] = 0xFF;
    e.b[5] = 0xFF;
    e.b[6] = 0xFF;
    e.b[7] = 0xFF;
    for (i = 0; i < gControllerCount; i++) {
        *p++ = e;
    }
    p->b[0] = 0xFE;
}
