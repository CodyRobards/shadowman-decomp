#ifndef _SHIFTL
#define _SHIFTL(v, s, w) ((unsigned int)(((unsigned int)(v) & ((0x01 << (w)) - 1)) << (s)))
#endif
#ifndef gDPNoParam
#define gDPNoParam(pkt, cmd) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(cmd, 24, 8); _g->words.w1 = 0; }
#endif
#ifndef gDPPipeSync
#define gDPPipeSync(pkt) gDPNoParam(pkt, 0xE7)
#endif
#ifndef gDPSetCombine
#define gDPSetCombine(pkt, muxs0, muxs1) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xFC, 24, 8) | _SHIFTL(muxs0, 0, 24); _g->words.w1 = (unsigned int)(muxs1); }
#endif
#ifndef gSPSetOtherMode
#define gSPSetOtherMode(pkt, cmd, sft, len, data) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(cmd, 24, 8) | _SHIFTL(32 - (sft) - (len), 8, 8) | _SHIFTL((len) - 1, 0, 8)); _g->words.w1 = (unsigned int)(data); }
#endif
extern unsigned char D_8007DB7A;
extern unsigned char D_8007DC06;
extern float D_8002D200;
extern float D_8002D204;
s32 func_80104BF0();
s32 func_8021F16C();
s32 func_8021F1E0();
s32 func_8021F4D0();
s32 func_8021FB8C();
s32 func_80220A84();
s32 func_80220B14();
s32 func_802214F8();
s32 func_8022ECC0();
s32 func_802428D8();
s32 func_802D5668();
s32 func_802DA9F0();
extern char D_101760[];
extern u8 D_8002C1BD;
extern s32 D_800458F4;
extern volatile unsigned int D_80045F90[];
extern char D_8004AE08[];
extern u16 D_80052776;
typedef union 
{
  struct 
  {
    unsigned int w0;
    unsigned int w1;
  } words;
  long long force_structure_alignment;
} Gfx;
extern Gfx *D_80056998;
extern s32 D_800753E4;
extern s32 D_8007C440;
extern char D_8007DB68[];
extern char D_8007DB78[];
int abs(int);
void func_802D65E8(void)
{
  s32 *hoist_D_8007DB68;
  void *_cur1;
  u32 var_v0;
  u16 temp_v1_2;
  void *temp_a3;
  void *temp_v0;
  void *temp_v1;
  if (D_8002C1BD != 0)
  {
    func_802428D8();
  }
  gDPPipeSync(D_80056998++);
  gSPSetOtherMode(D_80056998++, 0xe3, 19, 1, 0);
  gSPSetOtherMode(D_80056998++, 0xe2, 2, 1, 4);
  gDPSetCombine(D_80056998++, 0x119623, 0xFF2FFFFF);
  if (((D_800753E4 == 4) && (D_8007DB7A == 0)) && ((*((u8 *) (((char *) ((D_800458F4 * 0x14) + D_8007C440)) + 0x11))) != 0))
  {
    func_8021F16C(0xF);
  }
  func_8021F4D0();
  func_80220B14();
  func_8022ECC0(0, 0);
  func_80220A84();
  func_8021F1E0();
  func_802D5668();
  if (D_8007DB7A != 0)
  {
    hoist_D_8007DB68 = D_8007DB68;
    temp_v1_2 = (*((u16 *) (((char *) hoist_D_8007DB68) + 0xC))) - (D_80052776 * 2);
    *((u16 *) (((char *) hoist_D_8007DB68) + 0xC)) = temp_v1_2;
    if (((s16) temp_v1_2) < 0)
    {
      *((u16 *) (((char *) hoist_D_8007DB68) + 0xC)) = (u16) (temp_v1_2 + 0xFE);
    }
    {
      unsigned char *global_address = &D_8007DC06;
      var_v0 = abs(((s16) (*((u16 *) (((char *) hoist_D_8007DB68) + 0xC)))) - 0x7F);
      var_v0 = var_v0 * 2;
      func_802214F8(D_101760, *(((*global_address) * 4) + D_80045F90), 0xBE, 0xFF, var_v0 & 0xFF);
    }
    if ((*((s32 *) (((char *) hoist_D_8007DB68) + 4))) == 0)
    {
      *((s32 *) (((char *) hoist_D_8007DB68) + 4)) = func_80104BF0(D_8004AE08, 0x3B);
    }
    func_8021FB8C((s16) ((s32) (D_8002D200 * (*((f32 *) 0x21D4A4)))), (s16) ((s32) (D_8002D204 * (*((f32 *) 0x21D4A8)))), (s16) ((s32) (D_8002D200 * (*((f32 *) 0x21D4AC)))), (s16) ((s32) (D_8002D204 * (*((f32 *) 0x21D4B0)))), 0xA0, 0x40, *((s32 *) (((char *) hoist_D_8007DB68) + 4)), (float) 0, 0, 3, 0xFF, 0xFF, 0xFF, 0xA0);
    func_802DA9F0(0);
  }
}

