extern unsigned char D_8007DB9B;
extern unsigned char D_8007DB83;
s32 func_8029F6F8();
extern s32 D_8002D2B4;
extern char D_80036BE8[];
extern s32 D_80074CF8;
extern void *D_8007BAF4[3];
extern s32 D_8007BB20;
extern char D_8007DB78[];
void func_8029FC10(void)
{
  s32 *table;
  char *obj;
  void *next;
  s32 found;
  s32 id;
  s32 *p;
  table = &D_80074CF8;
  D_8007BB20 = 0;
  obj = (char *)D_8007BAF4[0];
  while (obj != NULL)
  {
    next = *(void **)(obj + 0x3C);
    if (*(void **)(obj + 0x48) != 0 && *(void **)(obj + 0x48) == D_80036BE8)
    {
      id = *(s16 *)(obj + 0x70);
      found = 1;
      if (id != -1 && id != D_8002D2B4)
      {
        found = 0;
        for (p = table; *p != -1; p++)
        {
          if (*p == id)
          {
            found = 1;
            break;
          }
        }
      }
      if (found == 1 && D_8007DB78[0x23] == 0 && D_8007DB78[0xB] == 0)
      {
        func_8029F6F8(obj, found);
      }
    }
    obj = (char *)next;
  }
}
