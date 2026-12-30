typedef struct {
  u32 file_size;
  u32 game_code;
  u16 company_code;
  char ext_name[4];
  char game_name[16];
} PState;
typedef struct {
  s32 name[6];
  PState state;
  u16 pages;
  u8 unk3A;
  u8 unk3B;
} PEntry;
typedef struct {
  u8 queue[0x20];
  PEntry entries[16];
  s32 mode;
  u8 pad3E4[4];
  u8 unk3E8;
  u8 unk3E9;
  u8 unk3EA;
  u8 index;
  u8 pad3EC[0xA];
  u16 unk3F6;
  u16 unk3F8;
  u16 unk3FA;
  s16 unk3FC;
  u16 unk3FE;
  s32 unk400;
} PMgr;
typedef struct {
  s32 type;
  u8 unk4;
  u8 unk5;
  u8 pad6[0xA];
  void *unk10;
  void *unk14;
} PReq;
extern PMgr gSaveMenuState;
extern PReq gSaveRequest;
extern u8 D_80046380[];
extern u8 D_8005901C[];
extern s32 D_2D70A8[];
s32 receiveMessage(void *, void *, s32);
s32 sendMessage(void *, void *, s32);
void setMem(void *, s32, s32);
s32 mapSaveReply(s32);
void func_802DA198(void *, void *);
u8 func_802DA654(void);

s32 step_save_pak_scan(void)
{
  s32 msg;
  s32 result;
  PEntry *e_1;
  PEntry *e_2;
  PEntry *e_3;
  PEntry *e_4;

  receiveMessage(&gSaveMenuState, &msg, 1);
  result = mapSaveReply(msg);
  switch ((u32) gSaveMenuState.mode)
  {
    case 0:
      if (result != 0)
        return result;
      gSaveMenuState.mode = 1;
      gSaveRequest.type = 1;
      gSaveRequest.unk5 = gSaveMenuState.index;
      gSaveRequest.unk14 = &gSaveMenuState.entries[gSaveMenuState.index].state;
      sendMessage(D_8005901C, D_80046380, 1);
      return 1;
    case 1:
      if (result == 6)
      {
        e_1 = (PEntry *) (gSaveMenuState.index << 4);
        e_2 = (PEntry *) ((u32) e_1 - gSaveMenuState.index);
        e_3 = (PEntry *) ((u32) gSaveMenuState.entries + ((u32) e_2 << 2));
        setMem(e_3, 0, sizeof(PEntry));
        __builtin_memcpy(e_3->name, D_2D70A8, 6);
        e_3->unk3B = 0;
        e_3->pages = 0;
        e_3->unk3A = 1;
        gSaveMenuState.unk3F6++;
      }
      else if (result == 0)
      {
        e_4 = &gSaveMenuState.entries[gSaveMenuState.index];
        func_802DA198(&e_4->state, e_4);
        e_4->unk3A = 0;
        e_4->unk3B = 0;
        e_4->pages = (u32) (e_4->state.file_size + 0xFF) >> 8;
        gSaveMenuState.unk3FA += *(volatile u16 *)&e_4->pages;
        gSaveMenuState.unk3F8++;
        if (e_4->state.company_code == 0x3531 && e_4->state.game_code == 0x4E534445)
        {
          e_4->unk3B = 1;
          gSaveMenuState.unk3E8++;
        }
      }
      else
        return result;
      gSaveMenuState.index++;
      gSaveRequest.unk5 = gSaveMenuState.index;
      gSaveRequest.unk14 = &gSaveMenuState.entries[gSaveMenuState.index].state;
      if (gSaveMenuState.index >= 16)
      {
        gSaveMenuState.mode = 2;
        gSaveRequest.type = 2;
        gSaveRequest.unk10 = &gSaveMenuState.unk400;
      }
      sendMessage(D_8005901C, D_80046380, 1);
      return 1;
    case 2:
      if (result != 0)
        return result;
      gSaveMenuState.mode = 3;
      gSaveMenuState.unk3FC = gSaveMenuState.unk400 / 256;
      gSaveMenuState.unk3EA = func_802DA654();
    case 3:
      return 0;
    default:
      return 1;
  }
}
