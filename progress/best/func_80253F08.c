s32 func_80254840(void *, f32);
extern s32 jtbl_2033D8;
struct __rows___base_jtbl_2033D8_4
{
  struct 
  {
    s32 m0;
  } e[1];
};
s32 *func_80253F08(void *arg0)
{
  volatile int pad;
  s32 *__base_jtbl_2033D8;
  u32 temp_v1;
  u32 *temp_s0;
  void *temp_s1;
  temp_s1 = *((s32 **) (((char *) arg0) + 8));
  temp_s0 = *((u32 **) (((char *) temp_s1) + 0x6C));
  if (((u32) ((*temp_s0) - 4)) < 3U)
  {
    func_80254840(temp_s1, 40000.0f);
  }
  temp_v1 = *temp_s0;
  if (temp_v1 >= 7U)
  {
    __base_jtbl_2033D8 = &jtbl_2033D8;
    return __base_jtbl_2033D8;
  }
  return ((struct __rows___base_jtbl_2033D8_4 *) __base_jtbl_2033D8)->e[temp_v1].m0;
}

