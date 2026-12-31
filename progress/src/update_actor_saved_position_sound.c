#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
typedef struct { s32 a, b, c; } Words3;
s32 play_sound(); s32 play_sound_at(void *, s32, s32); s32 set_flag(s32); s32 flag_is_set(s32); extern s32 gLevelId;
/**
 * Actor behaviour update. In phase 0 it saves the actor's world position (y/z truncated to integers)
 * into its behaviour state and plays a sound chosen by the actor id (0x21F, 0x12D/0x12E, 0x164) and
 * the current level; in phases 0 and 2 it stops the sound if the sound info selects variant 1, then
 * advances the behaviour to phase 1.
 */
void update_actor_saved_position_sound(void *arg0) {
 s32 soundId; s32 phase; u16 actorId; void *temp_s1,*temp_s2,*temp_s3,*var_a0;
 temp_s1=(*(void**)((s8 *)arg0 + 8)); temp_s2=(*(void**)((s8 *)temp_s1 + 0x6C)); phase=(*(s32*)((s8 *)temp_s2 + 0));
 if(phase==0||phase==2) { temp_s3=(*(void**)((s8 *)arg0 + 0xC));
  if(phase==0) {
   (*(s32*)((s8 *)temp_s2 + 0x18))=0;
   (*(s32*)((s8 *)temp_s2 + 4))=(s32)(*(f32*)((s8 *)temp_s1 + 0x28));
   (*(s32*)((s8 *)temp_s2 + 8))=(s32)(*(f32*)((s8 *)temp_s1 + 0x2C));
   *(Words3 *)((s8 *)temp_s2 + 0xC) = *(Words3 *)((s8 *)temp_s1 + 0x24);
   if((*(s16*)((s8 *)arg0 + 0x14))==0x21F) { play_sound(0x181,temp_s1+0x24,0); if(flag_is_set(0x2A)==0)set_flag(0x2A); }
   actorId=(u16)(*(s16*)((s8 *)arg0 + 0x14));
   if ((u32)(actorId-0x12D)<2U) {
       play_sound(0x19A,temp_s1+0x24,0); var_a0=temp_s1+0x24; soundId=0x19B;
       (*(s32*)((s8 *)temp_s2 + 0x1C))=play_sound_at(var_a0,0x7F,soundId);
   } else {
       if((s16)actorId==0x164) { var_a0=temp_s1+0x24; soundId=0xF4;
       (*(s32*)((s8 *)temp_s2 + 0x1C))=play_sound_at(var_a0,0x7F,soundId);
         } else if(gLevelId==0xE) play_sound(-1,temp_s1+0x24,0);
   }
  }
  if((*(u8*)((s8 *)temp_s3 + 0x28))==1)play_sound(-1,temp_s1+0x24,0);
  (*(s32*)((s8 *)temp_s2 + 0))=1;
 }
}

