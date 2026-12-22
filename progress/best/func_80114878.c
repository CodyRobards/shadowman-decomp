typedef struct 
{
  s32 status;
  void *queue;
  s32 channel;
  u8 pad0C[0x59];
  u8 activeBank;
} Pak;
typedef struct 
{
  u8 dummy;
  u8 txsize;
  u8 rxsize;
  u8 command;
  u16 address;
  u8 data[32];
  u8 dataCrc;
} MotorPacket;
typedef struct 
{
  u8 dummy;
  u8 txsize;
  u8 rxsize;
  u8 command;
  u8 addrh;
  u8 addrl;
  u8 data[32];
  u8 datacrc;
  u8 end;
} BytePacket;
s32 func_80114D60(void *, s32, u16, u8 *);
s32 func_80115120(void *, s32, u16, u8 *, s32);
s32 func_801154E0(u32);
extern s32 D_80027700[];
extern u32 D_8004EE40[][16];
extern u32 D_8004EF60[][16];
extern u8 D_8004EF40[];
extern u8 D_8004F060[];
s32 func_80114878(void *queue, Pak *pak, s32 channel)
{
  union {
    u8 probe[32];
    volatile u16 address;
  } scratch;
  MotorPacket packet;
  MotorPacket *pkt;
  MotorPacket *pkt_1;
  s32 ret;
  s32 lit_80;
  s32 lit_FE;
  s32 i;
s32 __repair_phase_i;
  u8 *bytes;
  u8 *bytes_1;
  u8 *fill0;
  u8 *fill1;
  u32 *words;
u32 *__repair_phase_words;
  u8 *start;
  u8 *stop;
  u32 *startWords;
  u32 *stopWords;
  pak->queue = queue;
  pak->channel = channel;
  pak->status = 0;
  pak->activeBank = 0x80;
  lit_FE = 0xFE;
  i = 31;
  bytes_1 = &scratch.probe[31];
  do
  {
    *bytes_1 = lit_FE;
    --i;
    --bytes_1;
  }
  while (i >= 0);
  ret = func_80115120(queue, channel, 0x400, scratch.probe, 0);
  if (ret == 2)
  {
    ret = func_80115120(queue, channel, 0x400, scratch.probe, 0);
  }
  if (ret != 0)
  {
    return ret;
  }
  ret = func_80114D60(queue, channel, 0x400, scratch.probe);
  if (ret == 2)
  {
    ret = 4;
  }
  if (ret != 0)
  {
    return ret;
  }
  if (scratch.probe[31] == 0xFE)
  {
    return 11;
  }
  lit_80 = 0x80;
  i = 31;
  bytes = &scratch.probe[31];
  do
  {
    *bytes = lit_80;
    --i;
    --bytes;
  }
  while (i >= 0);
  ret = func_80115120(queue, channel, 0x400, scratch.probe, 0);
  if (ret == 2)
  {
    ret = func_80115120(queue, channel, 0x400, scratch.probe, 0);
  }
  if (ret != 0)
  {
    return ret;
  }
  ret = func_80114D60(queue, channel, 0x400, scratch.probe);
  if (ret == 2)
  {
    ret = 4;
  }
  if (ret != 0)
  {
    return ret;
  }
  if (scratch.probe[31] != 0x80)
  {
    return 11;
  }
  if (D_80027700[channel] != 0)
  {
    goto __shared_return_0;
  }
  i = 0;
  {
    u8 *f0 = D_8004EF40;
    s32 fill = 1;
    do
    {
      u8 *f1 = D_8004F060;
      u32 offset = i;
      offset += (u32) f0;
      *(u8 *) offset = fill;
      i[f1] = 0;
      i++;
    }
    while (i < 32);
  }
  pkt_1 = &packet;
  fill0 = D_8004EF40;
  start = (u8 *) D_8004EE40[channel];
  startWords = D_8004EE40[channel];
  i = 14;
  words = (u32 *) (start + 0x38);
  do { do
  {
    *words = 0;
    --i;
    --words;
  }
  while (i >= 0);
  startWords[15] = 1;
  pkt_1->dummy = 0xFF;
  pkt_1->txsize = 0x23;
  pkt_1->rxsize = 1;
  pkt_1->command = 3;
  {
    u8 crc = func_801154E0(0x600);
    scratch.address = 0x600;
    packet.address = (scratch.address << 5) | crc;
  }
  pkt_1->dataCrc = 0xFF;
  i = 0; } while (0);
  do { do
  {
    pkt_1->data[i] = *(fill0++);
    i++;
  }
  while (i < 32);
  if (channel != 0)
  {
    for (i = 0; i < channel; i++)
    {
      *(start++) = 0;
    }

  }
  *((BytePacket *) start) = *((BytePacket *) (&packet));
  start[40] = 0xFE;
  pkt = &packet;
  fill1 = D_8004F060;
  stop = (u8 *) D_8004EF60[channel];
  stopWords = D_8004EF60[channel];
  i = 14;
  __repair_phase_words = (u32 *) (stop + 0x38);
  do
  {
    *__repair_phase_words = 0;
    --i;
    --__repair_phase_words;
  }
  while (i >= 0); } while (0);
  stopWords[15] = 1;
  pkt->dummy = 0xFF;
  pkt->txsize = 0x23;
  pkt->rxsize = 1;
  pkt->command = 3;
  {
    u8 crc = func_801154E0(0x600);
    scratch.address = 0x600;
    packet.address = (scratch.address << 5) | crc;
  }
  pkt->dataCrc = 0xFF;
  __repair_phase_i = 0;
  do
  {
    pkt->data[__repair_phase_i] = *(fill1++);
    __repair_phase_i++;
  }
  while (__repair_phase_i < 32);
  do
  {
    if (channel != 0)
    {
      for (i = (float) 0; i < channel; i++)
      {
        *(stop++) = 0;
      }

    }
  }
  while (0);
  *((BytePacket *) stop) = *((BytePacket *) (&packet));
  stop[40] = 0xFE;
  D_80027700[channel] = 1;
  __shared_return_0:
  return 0;

}



