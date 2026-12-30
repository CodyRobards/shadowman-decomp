typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[5];
    u8 unk11;
    u8 unk12;
    u8 unk13;
} Info802D5668;

typedef struct {
    u8 pad0[0xC];
    Info802D5668 *unkC;
} Node802D5668;

typedef struct {
    s32 unk0;
    Node802D5668 *unk4;
    u32 unk8;
    u32 unkC;
} Entry802D5668;

typedef struct {
    u8 pad0[0x384];
    s32 unk384;
} State802D5668;

void draw_font_text(u8 *, u32, s32, s16, s32, s32, s32, s32);
u32 text_line_length(s32);
void queue_next_text_line(Node802D5668 *, s32);
extern Entry802D5668 gTextLineQueue[];
extern s32 gTextLineQueueDrawIndex;
extern s32 gTextLineQueueCurrentIndex;
extern s32 gTextLineStyleCode;
extern s32 gFrameTicks;
extern State802D5668 gScriptQueueState;
extern u8 gEffectState[];
extern u8 menuFont[];

void advance_and_draw_text_lines(void) {
    s32 i;
    Entry802D5668 *e;
    Info802D5668 *info;

    if (gTextLineQueue[gTextLineQueueCurrentIndex].unk0 != 0) {
        for (i = 0; i < gFrameTicks * 2; i++) {
#define CUR gTextLineQueue[gTextLineQueueCurrentIndex]
            CUR.unk8 = CUR.unkC;
            if (CUR.unk8 >= CUR.unkC) {
                if (CUR.unk8 < text_line_length(CUR.unk0)) {
                    CUR.unk8 = CUR.unkC;
                    queue_next_text_line(CUR.unk4, CUR.unk0 + CUR.unkC);
                } else {
                    gScriptQueueState.unk384 = -1;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        Entry802D5668 *e = &gTextLineQueue[(gTextLineQueueDrawIndex + i) % 4];
        if (e->unk0 != 0) {
            info = e->unk4->unkC;
            gTextLineStyleCode = info->unk8;
            if (gEffectState[2] == 0) {
                draw_font_text(menuFont, e->unk8, e->unk0,
                              (s16)((((menuFont[0] & 0x7F) - 2) * i) + *(f32 *)0x21B194),
                              info->unk11, info->unk12, info->unk13, 0xFF);
            }
        }
    }
}

