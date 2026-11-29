s32 alSynAddPlayer(s32, void *);
void *func_8010EED0(s32, s32, s32, s32, s32);
void alEvtqNew(void *, void *, s32);
void alEvtqNextEvent(void *, void *);
s32 func_8010F90C(void *, void *);
s32 func_8010F9A4(void *, s16 *, s32);
extern s32 D_10F6CC;
extern const s32 D_80027410;
void func_8010F160(void *arg0, void *arg1)
{
  s32 frame_pad[2];
  s16 sp18;
  u32 var_v1;
  void *temp_s0;
  void *temp_a0;
  __repair_rows_:
  {
    *((u32 *) (((char *) arg0) + 0x44)) = (u32) (*((u32 *) (((char *) arg1) + 0)));
    *((s32 *) (((char *) arg0) + 0x3C)) = -1;
    *((s32 *) (((char *) arg0) + 0x48)) = 0x3E80;
  }

  if (0)
  {
    goto __repair_rows_;
  }
  temp_s0 = func_8010EED0(0, 0, *((s32 *) (((char *) arg1) + 8)), 1, (*((u32 *) (((char *) arg1) + 0))) * 0x30);
  *((void **) (((char *) arg0) + 0x40)) = temp_s0;
 do { var_v1 = 0; if ((*((u32 *) (((char *) arg1) + 0))) != 0) { __repair_rows: { *((s32 *) (((char *) temp_s0) + 0x1C)) = 0; temp_s0 += 0x30; var_v1 += 1; } if (var_v1 < ((u32) (*((u32 *) (((char *) arg1) + 0))))) { goto __repair_rows; } } func_8010F890(temp_s0 = arg0 + 0x14, func_8010EED0(0, 0, *((s32 *) (((char *) arg1) + 8)), 1, (*((s32 *) (((char *) arg1) + 4))) * 0x1C), *((s32 *) (((char *) arg1) + 4))); *((s32 *) (((char *) arg0) + 0)) = 0; *((void **) (((char *) arg0) + 4)) = arg0; *((s32 *) (((char *) arg0) + 0x38)) = (s32) D_80027410; } while (0);
  *((s32 **) (((char *) arg0) + 8)) = &D_10F6CC;
  alSynAddPlayer(D_80027410, arg0);
  sp18 = 5;
  func_8010F9A4(temp_s0, &sp18, *((s32 *) (((char *) arg0) + 0x48)));
  *((s32 *) (((char *) arg0) + 0x4C)) = func_8010F90C(temp_s0, arg0 + 0x28);
}
