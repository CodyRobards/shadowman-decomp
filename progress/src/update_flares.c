extern s32 update_flare_source();
extern s32 gActiveModelId;
extern char D_80036BE8[];
extern s32 gActiveObjectIds[];
extern void *gActiveParticles[];
extern s32 gFlareCount;
extern u8 gEffectState[];
static inline s32 isListed(s16 id)
{
  s32 i;
  s32 found = 1;
  if (id != -1 && id != gActiveModelId)
  {
    found = 0;
    for (i = 0; gActiveObjectIds[i] != -1; )
    {
      if (gActiveObjectIds[i++] == id)
      {
        found = 1;
        break;
      }
    }
  }
  return found;
}
void update_flares(void)
{
  char *obj;
  char *next;
  obj = gActiveParticles[0];
  gFlareCount = 0;
  while (obj != NULL)
  {
    next = *(char **)(obj + 0x3C);
    if (*(void **)(obj + 0x48) != 0 && *(void **)(obj + 0x48) == D_80036BE8)
    {
      if (isListed(*(s16 *)(obj + 0x70)) == 1 && gEffectState[0x23] == 0 && gEffectState[0xB] == 0)
      {
        update_flare_source(obj);
      }
    }
    obj = next;
  }
}

