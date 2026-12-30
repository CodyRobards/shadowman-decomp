s32 stream_read_u32(s32);
void func_80241EAC(void);
extern s32 gLevelStream;
typedef struct { s8 a, b, c, d; s16 e; s16 pad[3]; } Ent;
extern Ent gPaletteCycleSlots[8];

void func_80241DC0(void) {
    Ent *p;
    s32 i;

    func_80241EAC();
    stream_read_u32(gLevelStream);
    for (i = 0, p = gPaletteCycleSlots; i < 8; i++, p++) {
        p->a = stream_read_u32(gLevelStream);
        p->b = stream_read_u32(gLevelStream);
        p->c = stream_read_u32(gLevelStream);
        p->d = stream_read_u32(gLevelStream);
        p->e = stream_read_u32(gLevelStream) * 2;
    }
}

