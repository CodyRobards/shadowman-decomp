extern u32 D_800458E0;
extern s32 gLevelStream;
s32 stream_read_u32(s32);
s16 stream_read_s16(s32);
s32 stream_read_u8(s32);
f32 stream_read_f32(s32);
s32 stream_read_color24(s32);
typedef struct 
{
  f32 f;
  s32 p;
} VE;
typedef struct E
{
  s16 type;
  s16 cnt;
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  f32 e;
  f32 f;
  s32 g;
  f32 h;
  f32 i;
  f32 j;
  f32 pad2C;
  f32 pad30;
  VE *vp;
  f32 k;
  f32 l;
  s16 m;
  s16 n;
  u8 *str;
  f32 o;
  f32 p;
  s16 q;
  s16 r;
  s16 s;
  s16 pad56[3];
} E;
/* Loads this model's effect records out of the data stream: it drops the
   stream header, clears every table slot, then fills numRecs records with
   their parameters, vertex lists and type-5 strings. */
void load_effect_records(E *effects, s32 bank, unsigned long payload, unsigned long targets)
{
  u16 __repair_c_u16;
  u32 idx;
  u32 itemIdx;
  u16 payloadOff;
  s32 numRecs;
  s32 recType;
  s32 numItems;
  u8 strLen;
  f32 half;
  numRecs = stream_read_s16(gLevelStream);
  stream_read_s16(gLevelStream);
  payloadOff = 0;
  stream_read_u32(gLevelStream);
  idx = 0;
  if (D_800458E0 != 0)
  {
    do
    {
      effects[idx].type = -1;
    } while (++idx < D_800458E0);
  }

  idx = 0;
  if (numRecs != 0)
  {

    do
    {
    effects[idx].type = stream_read_u8(gLevelStream) & 0xFF;
    effects[idx].s = stream_read_u8(gLevelStream) & 0xFF;
    effects[idx].m = stream_read_s16(gLevelStream);
    effects[idx].n = stream_read_s16(gLevelStream);
    effects[idx].a = stream_read_f32(gLevelStream);
    effects[idx].b = stream_read_f32(gLevelStream);
    effects[idx].c = stream_read_f32(gLevelStream);
    effects[idx].h = effects[idx].a; effects[idx].i = effects[idx].b; effects[idx].j = effects[idx].c;
    effects[idx].d = stream_read_s16(gLevelStream);
    effects[idx].e = stream_read_f32(gLevelStream);
    effects[idx].f = stream_read_s16(gLevelStream) * (1.0f / 4096.0f);
    effects[idx].o = stream_read_s16(gLevelStream) * (1.0f / 4096.0f);
    effects[idx].p = stream_read_s16(gLevelStream) * (1.0f / 4096.0f);
    effects[idx].q = stream_read_s16(gLevelStream);
    effects[idx].r = stream_read_s16(gLevelStream);
    effects[idx].k = stream_read_s16(gLevelStream) * (1.0f / 4096.0f);
    effects[idx].l = stream_read_s16(gLevelStream) * (1.0f / 4096.0f);
    effects[idx].g = stream_read_color24(gLevelStream);
    recType = effects[idx].type;
    if (recType < 6)
    {
      if (recType >= 2)
      {
        numItems = stream_read_s16(gLevelStream);
        effects[idx].cnt = numItems;
        effects[idx].vp = (VE *) ((*(&payload)) + payloadOff);
        payloadOff += numItems * 8;
        while (payloadOff & 3)
        {
          payloadOff++;
        }

        for (itemIdx = 0; itemIdx < ((u32) numItems); itemIdx++)
        {
          effects[idx].vp[itemIdx].p = (*(&targets)) + (stream_read_s16(gLevelStream) << 3);
          effects[idx].vp[itemIdx].f = stream_read_s16(gLevelStream) * (1.0f / 4096.0f);
        }

      }
    }
    if (effects[idx].type == 5)
    {
      strLen = stream_read_u8(gLevelStream); __repair_c_u16 = strLen;
      effects[idx].str = (u8 *) ((*(&payload)) + payloadOff);
      payloadOff += (__repair_c_u16) + 1;
      while (payloadOff & 3)
      {
        payloadOff++;
      }

      for (itemIdx = 0; itemIdx < ((u32) (__repair_c_u16)); itemIdx++)
      {
        effects[idx].str[itemIdx] = stream_read_u8(gLevelStream);
      }

      effects[idx].str[__repair_c_u16] = 0;
    }
    } while (++idx < (u32)numRecs);
  }
}
