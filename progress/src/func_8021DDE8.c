typedef struct { u32 w0; u32 w1; } GfxCmd;
typedef struct { GfxCmd main[0x200]; GfxCmd second[0x80]; GfxCmd third[0x80]; u8 pad[0x88]; } FrameLists;
extern FrameLists D_80053910[];
extern s32 gFrameBufferIndex;
extern u32 gFrameBuffers[];
extern u32 menuAssetBase;
extern s32 D_800591E0;
extern GfxCmd *D_80053878;
extern GfxCmd *gDisplayListPosLayer0;
extern GfxCmd *D_80053880;
extern GfxCmd *D_80053884;
extern GfxCmd *gDisplayListPos;
extern GfxCmd *D_8005699C;
extern GfxCmd *D_800569A0;
extern GfxCmd *gDisplayListPosLayer2;
extern GfxCmd *D_800569A8;

#define GCMD(pkt, a, b) { GfxCmd *_g = (GfxCmd *)(pkt); _g->w0 = (a); _g->w1 = (u32)(b); }
#define RMODE(pkt, a, b) { if (D_800591E0 & 0x40) { GCMD(pkt, 0xE200001C, a); } else { GCMD(pkt, 0xE200001C, b); } }

void func_8021DDE8(void)
{
    GfxCmd *p;
    GfxCmd *q;
    GfxCmd *r;
    s32 i = gFrameBufferIndex;

    gDisplayListPosLayer0 = D_80053910[i].main;
    q = D_80053910[i].second;
    D_80053880 = gDisplayListPosLayer0;
    D_80053878 = gDisplayListPosLayer0 + 0x200;
    D_8005699C = q;
    D_80053884 = q + 0x80;
    gDisplayListPos = q;
    gDisplayListPosLayer2 = (r = D_80053910[i].third);
    D_800569A8 = r;
    D_800569A0 = r + 0x80;
    GCMD(gDisplayListPosLayer0++, 0xDB060000, 0);
    GCMD(gDisplayListPosLayer0++, 0xDB060004, gFrameBuffers[i]);
    GCMD(gDisplayListPosLayer0++, 0xDB060008, menuAssetBase);
    GCMD(gDisplayListPosLayer0++, 0xE7000000, 0);
    GCMD(gDisplayListPos++, 0xE7000000, 0);
    GCMD(gDisplayListPos++, 0xE3001001, 0);
    RMODE(gDisplayListPos++, 0x504A50, 0x504240);
    GCMD(gDisplayListPos++, 0xE3001801, 0x80);
    GCMD(gDisplayListPosLayer2++, 0xE7000000, 0);
    RMODE(gDisplayListPosLayer2++, 0x553078, 0x553048);
}
