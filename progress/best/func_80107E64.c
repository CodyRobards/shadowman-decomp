extern u32 D_8004DA90;
extern volatile unsigned int jtbl_100588[];
s32 func_80107E64(void)
{
  u32 i = D_8004DA90;
  if (i >= 5)
  {
    return 0;
  }
  return jtbl_100588[i];
}

