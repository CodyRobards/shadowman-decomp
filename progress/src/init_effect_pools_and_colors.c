void init_particle_and_flare_effects(void);
void init_spawn_node_pool(void);
void init_effect_node_pool(void);
extern u8 effectColor[];
extern u8 gWhiteSpriteColor[];
extern u8 gBurstColor[];
extern u8 gSparkleColors[];
/**
 * Initialises the particle/flare, spawn-node and effect-node pools, then sets the preset effect
 * colours: the single white sprite colour (alpha 0x40) and, for each of the four entries, the effect
 * colour, burst colour (both rgb 255,200,200) and sparkle colour (rgb 8,255,210, alpha 8).
 */
void init_effect_pools_and_colors(void)
{
  s32 colorIndex;
  u8 *effectColorEntry;
  u8 *burstColorEntry;
  u8 *sparkleColorEntry;
  init_particle_and_flare_effects();
  init_spawn_node_pool();
  init_effect_node_pool();
  gWhiteSpriteColor[2] = 0xFF;
  gWhiteSpriteColor[1] = 0xFF;
  gWhiteSpriteColor[0] = 0xFF;
  gWhiteSpriteColor[3] = 0x40;
  for (colorIndex = 0; colorIndex < 4; colorIndex++)
  {
    effectColorEntry = &effectColor[colorIndex * 4];
    effectColorEntry[0] = 0xFF;
    effectColorEntry[2] = 0xC8;
    effectColorEntry[1] = 0xC8;
    effectColorEntry[3] = 0xFF;
    burstColorEntry = &gBurstColor[colorIndex * 4];
    burstColorEntry[3] = 0xFF;
    burstColorEntry[0] = 0xFF;
    burstColorEntry[2] = 0xC8;
    burstColorEntry[1] = 0xC8;
    sparkleColorEntry = &gSparkleColors[colorIndex * 4];
    sparkleColorEntry[3] = 8;
    sparkleColorEntry[0] = 8;
    sparkleColorEntry[1] = 0xFF;
    sparkleColorEntry[2] = 0xD2;
  }
}
