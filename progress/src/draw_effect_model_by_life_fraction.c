typedef struct { s32 a,b,c; } Words3;
typedef struct { u8 pad0[0x18]; Words3 eulerSource; Words3 position; f32 scale; s32 matrix[12]; s32 model; s32 flags1, flags2; u8 alpha; u8 pad71[0xF]; s32 image; } EffectDrawObject;
typedef struct { u8 pad0[0x2C]; f32 totalLife; f32 remainingLife; u8 pad34[0x20]; Words3 position; } EffectSource;
void build_euler_matrix(s32 *,s32 *); void set_model_color(s32,s32,s32,s32); void draw_object(void *,s32,s32,s32);
s32 acquire_object(s32); s32 get_model(s32,s32);
extern s32 D_8002C864; extern Words3 gParticleVelBase;
/**
 * Draws model 0x22 for this effect on the stack draw object, unless its
 * brightness reaches zero. The grey shade is the life fraction
 * (remainingLife/totalLife) scaled by the constant at 0x216AC0 and
 * truncated to a byte; the draw scale at +0x30 is the constant at
 * 0x216AC8 minus that fraction times itself. The position is copied from
 * the effect (+0x54), the Euler source words from gParticleVelBase, and
 * the matrix at +0x34 is built from them with build_euler_matrix. The
 * image comes from acquire_object(D_8002C864); the object is drawn with
 * draw_object(..., 6, 0x46, -1) tinted by the shade. Sibling of
 * draw_single_effect_copy; called through a table.
 */
void draw_effect_model_by_life_fraction(EffectSource *effect) {
 u8 shade; u32 shadeRaw; EffectDrawObject tmp; f32 scaledRatio, unusedConst, scaleBase; u8 pad[8];
 if (0) pad[0]=0;
 scaledRatio=(effect->remainingLife/effect->totalLife)* *(f32*)0x216AC0; unusedConst=*(f32*)0x216AC4;
 shadeRaw=(u32)scaledRatio;
 shade=shadeRaw;
 if(shade!=0) {
  do { tmp.position=effect->position; tmp.eulerSource=gParticleVelBase;
  tmp.model=get_model(0x22,0);
  tmp.flags2=0; tmp.flags1=0; tmp.alpha=0xFF;
  tmp.image=acquire_object(D_8002C864);
  scaleBase=*(f32*)0x216AC8; tmp.scale=scaleBase-((effect->remainingLife/effect->totalLife)*scaleBase);
  build_euler_matrix(&tmp.eulerSource.a,&tmp.matrix[0]); } while (0);
  set_model_color(shade,shade,shade,shade); draw_object(&tmp,6,0x46,-1);
 }
}
