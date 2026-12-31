s32 evict_model_cache_entry(s16);
extern s32 gAcquiredObjectTable;
extern volatile short D_80045C54[];
void *func_802D4538(void *arg0)
{
  s32 *__base_D_8002C2A0;
  __base_D_8002C2A0 = &gAcquiredObjectTable;
  evict_model_cache_entry(*((s16 *) (((char *) __base_D_8002C2A0) + 0x1A2)));
  *((s16 *) (((char *) __base_D_8002C2A0) + 0x1A2)) = (s16) D_80045C54[*((s32 *) (((char *) arg0) + 4))];
  return arg0 + 0xC;
}
