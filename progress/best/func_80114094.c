typedef struct 
{
  u8 b0;
  u8 b1;
  u8 flag;
  u8 b3;
  u16 val;
  u8 b6;
  u8 b7;
} Ent;
extern Ent D_8004EDF0[];
extern u8 D_8004EDEC[];
void func_80114094(u8 *arg0)
{
  u16 *arg1 = (u16 *) arg0;
  Ent *src = D_8004EDF0;
  u8 *cnt = D_8004EDEC;
  s32 i = 0;
  Ent e;
  if ((*cnt) != 0)
  {
    arg0 += 3;
 do { do { e = *src; arg0[-2] = (e.flag & 0xC0) >> 4; if (arg0[-2] == 0) { do { if (1) { *arg1 = e.val; } } while (0); arg0[-4] = e.b6; arg0[-3] = e.b7; } i++; src++; arg0 += 6; arg1 += 3; } while (i < (*cnt)); } while (0);
  }
}
