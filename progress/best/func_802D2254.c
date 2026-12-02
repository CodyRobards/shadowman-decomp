extern int D_8007C2D0;
extern float D_80045B50;
extern float D_80045B58;
extern void func_802D2688(void);
extern void func_802D27D0(void);
extern void func_802D282C(void);
extern void func_802D25C0(void);
extern void func_80233F78(void);
extern void func_80263CB0(void *);
extern void func_80236A18(void *, void *, void *);
extern void func_8011BDB0(double *, double *);
void func_802D2254(void)
{
  switch (D_8007C2D0)
  {
    case 2:
      func_80263CB0((void *) 0x800753E8);
      func_80233F78();
      break;

    case 1:
      goto shared_run_1;
      break;

    case 0:
 do { func_802D2688(); func_802D27D0(); func_802D282C(); break; } while (0);

    case 4:
      func_802D25C0();
      func_80236A18(0, 0, 0);
      func_80233F78();
      break;

    case 3:
      shared_run_1:
    func_802D2688();

      func_802D27D0();
      func_80236A18(0, 0, 0);
      func_802D282C();
      func_80233F78();
      break;

  }

  if (D_80045B50 > 0)
  {
    func_8011BDB0(0, 0);
  }
}
