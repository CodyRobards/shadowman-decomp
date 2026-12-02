extern volatile char jtbl_202858;
inline static volatile char *inline_fn(int arg0, volatile char *arg1)
{
  return arg0 + arg1;
}

s32 func_80243B08(void *arg0)
{
  volatile unsigned int temp_v1;
  temp_v1 = *((u32 *) (((char *) arg0) + 8));
  if (temp_v1 >= 5U)
  {
    return 1;
  }
  return *((s32 *) inline_fn(temp_v1 * 4, &jtbl_202858));
}

