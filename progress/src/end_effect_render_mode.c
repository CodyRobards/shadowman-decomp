typedef struct { u32 w0; u32 w1; } Gfx;
extern s32 gSystemFlags;
extern u8 D_8002C1BD;
extern Gfx *gDisplayListPosLayer0;
extern Gfx *gDisplayListPos;
extern s32 gActiveFadeMode;
extern u8 gFreezeUpdates;

void end_effect_render_mode(void) {
    Gfx *p; Gfx *q; Gfx *r; Gfx *s; Gfx *t; Gfx *u;
    if ((D_8002C1BD == 0) && !(gActiveFadeMode & 1) && (gSystemFlags & 0x40) && (gFreezeUpdates == 0)) {
        D_8002C1BD = 1;
        p = gDisplayListPos++; p->w0 = 0xE7000000; p->w1 = 0;
        q = gDisplayListPos++; q->w0 = 0xE3000A01; q->w1 = 0;
        r = gDisplayListPos++; r->w0 = 0xE200001C; r->w1 = 0x504A50;
        s = gDisplayListPosLayer0++; s->w0 = 0xFC127FFF; s->w1 = -0xDC8;
        t = gDisplayListPos++; t->w0 = 0xD9FEFFFF; t->w1 = 0;
        u = gDisplayListPos++; u->w0 = 0xE7000000; u->w1 = 0;
    }
}

