extern float gEffectFrameTimes[2];
extern s32 gView;
f32 yaw_between_points(void *, s32);
s32 set_model_color();
s32 draw_object();
s32 acquire_object();
s32 get_model(s32, f32);
/* Stack frame handed to draw_object for one effect particle (0x90 bytes):
 * rotation at +0x18 (yaw toward the view set below), position at +0x24,
 * scale at +0x30, model at +0x64, alpha at +0x70, acquired object at +0x80.
 * The matrix area at +0x34 is left for draw_object to fill.
 * (EffectDrawFrame in context.h is the same layout plus trailing stepped
 * vectors these single-particle drawers do not use; keep this 0x90-byte
 * form so the stack frame size stays as the original.) */
typedef struct
{
  u8 pad00[0x18];
  EffectVec rotation;
  EffectVec position;
  f32 scale;
  s32 matrixPad[0xC];
  s32 model;
  s32 unused68;
  s32 unused6C;
  u8 alpha;
  u8 pad71[0xF];
  s32 object;
  u8 pad84[0xC];
} ParticleDrawFrame;
/**
 * Advances one effect particle's animation frame and draws it while it lives.
 * The frame (+0x58) advances by the particle's +0x5C rate times the effect
 * frame time; past the limit constant at 0x215EBC it is clamped there and
 * life (+0x54) is cleared, ending the particle. While life is positive and
 * object 0x25 can be acquired, it builds a draw frame at the particle's
 * position, yawed to face the view (gView), with its scale, model 0x10,
 * opaque white color, and the truncated frame as the model index.
 */
void draw_effect_particle(EffectParticle *particle)
{
  ParticleDrawFrame frame;
  f32 zero;
  s32 frameIndex;
  f32 newFrame;
f32 __repair_phase_v;
  f32 frameLimit;
  { newFrame = particle->frame;
 newFrame += particle->drag * gEffectFrameTimes[1]; }
  frameLimit = *((f32 *) 0x215EBC);
  particle->frame = newFrame;
  if (frameLimit < newFrame)
  {
    particle->frame = *((f32 *) 0x215EBC);
    particle->life = 0.0f;
  }
  { { { __repair_phase_v = particle->life; } } }
  zero = 0.0f;
  if (!(__repair_phase_v <= zero))
  {
    frame.object = acquire_object(0x25);
    if (frame.object != 0)
    {
      { { { frame.position = *((EffectVec *) particle); } } }
      frame.rotation.z = zero;
      frame.rotation.x = zero;
      { { { frame.rotation.y = yaw_between_points(particle, gView); } } }
      frame.unused6C = 0;
      frame.unused68 = 0;
      { { { frame.scale = particle->scale; } } }
      { frame.alpha = 0xFF; }
      frame.model = get_model(0x10, zero);
      frameIndex = particle->frame;
      set_model_color(0xFF, 0xFF, 0xFF, 0xFF);
      draw_object(&frame, 4, 6, frameIndex);
    }
  }
}
