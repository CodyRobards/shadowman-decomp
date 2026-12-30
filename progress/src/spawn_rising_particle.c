void *spawn_particle();
extern f32 D_80036AF4;
extern char D_80036CF0[];
typedef struct 
{
  s32 w[3];
} __repair_words3;
typedef struct 
{
  unsigned char pad_0[4];
  float field_4;
  unsigned char pad_8[4];
  float field_C;
  float field_10;
  int field_14;
  unsigned char pad_18[56];
  float field_50;
  float field_54;
  unsigned char pad_58[4];
  float field_5C;
  unsigned char pad_60[19];
  signed char field_73;
} __repair_record_temp_v0;
/**
 * Spawns a particle at the given position (create_effect kind 4, with an upward velocity) and
 * initialises it if spawning succeeded. It copies the caller's velocity words into the particle's
 * velocity slot, zeroes two fields, sets several float fields (including the velocity.y slot's
 * neighbours at +0xC/+0x10/+0x54/+0x5C) from a ROM constant, sets +0x50 from another, and backs +0x54
 * off by the previous value of the shared cycling float D_80036AF4. That global is advanced by a ROM
 * step constant and reset to 0 once it passes the limit constant, and the particle's +0x4 field is
 * reduced by a further RO
 */
void spawn_rising_particle(s32 position, void *velocity)
{
  f32 previousPhase;
  f32 limitValue;
  f32 nextPhase;
  void *particle;
  void *particleToInit;
  particle = spawn_particle(position, 0, D_80036CF0);
  do
  {
 do { if (particle != NULL) { particleToInit = particle; particle = NULL; previousPhase = D_80036AF4; limitValue = *((f32 *) 0x215EEC); *((__repair_words3 *) (((char *) particleToInit) + 0x18)) = *((__repair_words3 *) (((s8 *) velocity) + 0x0)); ((__repair_record_temp_v0 *) particleToInit)->field_73 = 0; ((__repair_record_temp_v0 *) particleToInit)->field_14 = 0; nextPhase = D_80036AF4 + (*((f32 *) 0x215EF0)); ((__repair_record_temp_v0 *) particleToInit)->field_54 = limitValue; ((__repair_record_temp_v0 *) particleToInit)->field_5C = limitValue; ((__repair_record_temp_v0 *) particleToInit)->field_10 = limitValue; ((__repair_record_temp_v0 *) particleToInit)->field_C = limitValue; ((__repair_record_temp_v0 *) particleToInit)->field_50 = (f32) (*((f32 *) 0x215EF4)); ((__repair_record_temp_v0 *) particleToInit)->field_54 -= previousPhase; D_80036AF4 = nextPhase; if (limitValue < nextPhase) { D_80036AF4 = 0.0f; } ((__repair_record_temp_v0 *) particleToInit)->field_4 -= *((f32 *) 0x215EF8); } } while (0);
  }
  while (0);
}

