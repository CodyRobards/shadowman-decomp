void *spawn_particle(s32 *, s32, s32 *);
extern void *gCameraParticleEffect; extern s32 gCameraParticleEffectType; extern s32 gCamera;
typedef struct { unsigned char pad_0[80]; float duration; float life; unsigned char pad_58[27]; signed char state; } __repair_record_p;
/**
 * Control the camera particle effect from a script command.
 * Command 0 spawns the effect particle at the camera (if none is active)
 * and gives it its default duration/life and state 0; command 1 winds it
 * down by setting state 1 while it is still in state 0; command 2 forces
 * state 2 unless it has already advanced past that.
 */
void control_camera_particle_effect(s32 command) {
 void *newParticle;
 switch ((u32)command) {
 case 0:
 if (gCameraParticleEffect == 0) { newParticle=spawn_particle(&gCamera,0,&gCameraParticleEffectType); gCameraParticleEffect=newParticle; if(newParticle) { ((__repair_record_p*)newParticle)->duration=*(f32*)0x216170; ((__repair_record_p*)newParticle)->life=*(f32*)0x216174; ((__repair_record_p*)newParticle)->state=0; *(s32*)((s8*)gCameraParticleEffect+0xC)=0; return; } } return;
 case 1: if(gCameraParticleEffect && ((__repair_record_p*)gCameraParticleEffect)->state==0) { ((__repair_record_p*)gCameraParticleEffect)->state=command; return; } break;
 case 2: if(gCameraParticleEffect && ((__repair_record_p*)gCameraParticleEffect)->state<2) ((__repair_record_p*)gCameraParticleEffect)->state=command; break;
 }
}
