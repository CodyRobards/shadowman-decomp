typedef struct { s16 unk0; u8 unk2; u8 flags; u8 pad[0x1C]; } Rec;
extern Rec D_80030630[];
extern u8 D_80074C36;
extern u8 D_80074C32;
extern u8 D_8002C1BC;
extern void *D_80074C44;
extern void *D_80052778;
extern u8 D_0025FB78[];
extern u8 D_0025E928[];
extern u8 D_8002DB80[];
extern u8 D_8002DB90[];
extern u8 D_8002DBA0[];
extern u8 D_8002DBB0[];
extern s8 D_80074C3A[];
void func_80246DA8(void *);
void func_8025EEF4(s32);
void func_8025EF64(s32 arg0)
{
  Rec *r = &D_80030630[D_80074C36];
  s32 code = r->unk0;
  s32 mode;
  if (code == (-1)) goto fallback;
  if ((((r->flags & 8) != 0) && ((r->flags & D_80074C32) != 0)) && (((u32) code) < 30))
  {
    switch (code)
    {
      case 0: func_80246DA8(D_8002DB80); goto done;
      case 1: func_80246DA8(D_8002DB90); goto done;
      case 2: func_80246DA8(D_8002DBA0); goto done;
      case 3: func_80246DA8(D_8002DBB0); goto done;
      case 4:
        D_80074C44 = D_0025FB78;
        D_8002C1BC = 1;
        D_80052778 = D_0025E928;
        goto done;
    }
  }
  fallback:
  mode = (!arg0) ? (0x10) : (0x20);
  r = &D_80030630[D_80074C36];
  if ((r->flags & 8) == 0) goto call_eef4;
  func_8025EEF4(arg0);
  if ((D_80030630[D_80074C36].flags & D_80074C32) == 0) goto done;
  D_80074C3A[arg0] = D_80074C36;
  D_80030630[D_80074C36].flags &= 0xF7;
  D_80030630[D_80074C36].flags |= mode;
  goto done;
  call_eef4:
  func_8025EEF4(arg0);
  done:
  return;
}
