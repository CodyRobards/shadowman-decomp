extern f32 gEffectFrameTimes[];
s32 finish_expired_effect();
s32 play_sound_by_index();
s32 update_effect();

typedef struct {
  char pad0[0x30]; f32 f30; char pad34[0x1D]; s8 f51; char pad52[0x32]; f32 f84; f32 f88; f32 f8C; f32 f90; f32 f94; f32 f98;
} Obj;

void update_effect_copy_lifetime(Obj *o) {
  if (o->f51 == 0) {
    update_effect();
    o->f84 += o->f90;
    o->f88 += o->f94;
    o->f8C += o->f98;
    o->f8C += gEffectFrameTimes[1] * *(f32 *)0x216B00;
  }
  o->f30 -= gEffectFrameTimes[1];
  if (o->f30 <= 0.0f) {
    o->f30 = 0.0f;
  }
  if (o->f30 <= 0.0f) {
    play_sound_by_index(o, 0x40);
    finish_expired_effect(o);
  }
}
