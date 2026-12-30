extern s32 update_flare_source();
extern s32 gActiveModelId;
extern char gFlareParticleType[];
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
/**
 * Each frame, walks the active particle list, resets the flare count, and updates every particle whose
 * type is the flare type, whose model id is currently listed (or is the active model), and while two
 * effect-state flags are clear.
 */
void update_flares(void)
{
  char *particle;
  char *nextParticle;
  particle = gActiveParticles[0];
  gFlareCount = 0;
  while (particle != NULL)
  {
    nextParticle = *(char **)(particle + 0x3C);
    if (*(void **)(particle + 0x48) != 0 && *(void **)(particle + 0x48) == gFlareParticleType)
    {
      if (isListed(*(s16 *)(particle + 0x70)) == 1 && gEffectState[0x23] == 0 && gEffectState[0xB] == 0)
      {
        update_flare_source(particle);
      }
    }
    particle = nextParticle;
  }
}

