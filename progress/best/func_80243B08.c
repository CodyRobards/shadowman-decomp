extern volatile char jtbl_202858;
s32 func_80243B08(void *arg0)
{
  volatile unsigned int temp_v1;
  temp_v1 = *((u32 *) (((char *) arg0) + 8));
  if (temp_v1 >= 5U)
  {
    return 1;
  }
  return *((s32 *) ((temp_v1 * 4) + (&jtbl_202858)));
}

