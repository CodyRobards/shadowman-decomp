extern s32 gLevelStream;
u16 stream_read_s16(s32);
typedef struct {
  u16 unk0, unk2, unk4;
  u16 pad6[4];
  u16 unkE, unk10, unk12, unk14, unk16, unk18;
  u16 unk1A, unk1C, unk1E, unk20;
} Rec80233578;
void func_80233578(Rec80233578 *p, s32 n)
{
  u16 a, b, c;
  do {
    p->unk2 = stream_read_s16(gLevelStream);
    p->unk4 = stream_read_s16(gLevelStream);
    p->unk1A = stream_read_s16(gLevelStream);
    p->unk1C = stream_read_s16(gLevelStream);
    p->unk1E = stream_read_s16(gLevelStream);
    p->unk20 = stream_read_s16(gLevelStream);
    a = stream_read_s16(gLevelStream);
    b = stream_read_s16(gLevelStream);
    c = stream_read_s16(gLevelStream);
    p->unk0 = stream_read_s16(gLevelStream);
    p->unkE = p->unk1A - a;
    p->unk10 = p->unk1A + a;
    p->unk12 = p->unk1C - b;
    p->unk14 = p->unk1C + b;
    p->unk16 = p->unk1E - c;
    p->unk18 = p->unk1E + c;
    p++;
  } while (--n);
}

