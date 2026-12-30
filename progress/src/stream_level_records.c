extern s32 gLevelStream;
u16 stream_read_s16(s32);
u8 stream_read_u8(s32);
typedef struct {
  u16 unk0, unk2, unk4;
  u16 pad6[2];
  u8 unkA, unkB;
  u16 unkC, unkE, unk10, unk12, unk14, unk16;
  u16 unk18, unk1A, unk1C, unk1E;
  s32 unk20;
  u8 unk24;
  u8 pad25[3];
} Rec8023343C;
void stream_level_records(Rec8023343C *p, s32 n)
{
  u16 a, b, c;
  do {
    p->unk20 = 0;
    p->unk2 = stream_read_s16(gLevelStream);
    p->unk0 = stream_read_s16(gLevelStream);
    p->unk18 = stream_read_s16(gLevelStream);
    p->unk1A = stream_read_s16(gLevelStream);
    p->unk1C = stream_read_s16(gLevelStream);
    p->unk1E = stream_read_s16(gLevelStream);
    a = stream_read_s16(gLevelStream);
    b = stream_read_s16(gLevelStream);
    c = stream_read_s16(gLevelStream);
    p->unkC = p->unk18 - a;
    p->unkE = p->unk18 + a;
    p->unk10 = p->unk1A - b;
    p->unk12 = p->unk1A + b;
    p->unk14 = p->unk1C - c;
    p->unk16 = p->unk1C + c;
    p->unkA = stream_read_u8(gLevelStream);
    p->unkB = stream_read_u8(gLevelStream);
    p->unk24 = stream_read_u8(gLevelStream);
    p++;
  } while (--n);
}
