/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 play_sound(M2C_UNK, void *, s32);
M2C_UNK stop_sound_voice(s32);
extern s32 D_8002D4B4;
extern s32 gSlideLoopVoice;
extern f32 gFrameDelta;
typedef struct { unsigned char pad_0[40]; float slidePos; unsigned char pad_2C[64]; void * state; unsigned char pad_70[10]; short trigger; } __repair_record_temp_s0;
typedef struct { int state; float startPos; float endPos; } __repair_record_temp_s1;
/**
 * Reversing slide object: the actor's slide position (obj +0x28) travels
 * between the start and end positions stored in its state record. State 0
 * records the start, sets the end one span (0x203408) above it, clears the
 * loop voice and enters state 1. State 1 slides down toward the start at
 * gFrameDelta * 0x20340C per frame, clamping at the start; state 2 slides up
 * toward the end at gFrameDelta per frame, clamping at the end. Reaching an
 * end stops the looping travel sound (0x1BA, tracked in gSlideLoopVoice) and
 * plays the stop sound 0x1BB. When the trigger word (obj +0x7A) reaches 3 it
 * is cleared and the travel direction reverses, but only when the spawn-mode
 * word D_8002D4B4 matches the new direction (1 to go up, 0 to go down), which
 * also restarts the looping travel sound.
 */
void update_reversing_slide_object(void *holder) {
 f32 newPos,newPos_2,startPosTmp,objPosUp,endPosTmp,objPos;
 s32 stateValue; void *obj,*slideState;
 obj=M2C_FIELD(holder,void **,8); slideState=((__repair_record_temp_s0*)obj)->state; stateValue=((__repair_record_temp_s1*)slideState)->state;
 switch((u32)stateValue) {
 case 0: {
   f32 rangeSpan = *(f32*)0x203408;
   s32 *voiceSlot = &gSlideLoopVoice;
   ((__repair_record_temp_s1*)slideState)->startPos=(f32)((__repair_record_temp_s0*)obj)->slidePos;
   *voiceSlot = -1;
   ((__repair_record_temp_s1*)slideState)->endPos=(f32)(((__repair_record_temp_s0*)obj)->slidePos+rangeSpan);
   ((__repair_record_temp_s1*)slideState)->state=1;
   return;
 }
 case 1: { s32 nextState; objPos=((__repair_record_temp_s0*)obj)->slidePos;
 if (((__repair_record_temp_s1*)slideState)->startPos<objPos) { newPos=objPos-(gFrameDelta**(f32*)0x20340C); ((__repair_record_temp_s0*)obj)->slidePos=newPos; startPosTmp=((__repair_record_temp_s1*)slideState)->startPos; if(newPos<startPosTmp)((__repair_record_temp_s0*)obj)->slidePos=startPosTmp;
 } else if(gSlideLoopVoice!=-1){stop_sound_voice(gSlideLoopVoice);gSlideLoopVoice=-1;play_sound(0x1BB,obj+0x24,0);}
 if (((__repair_record_temp_s0*)obj)->trigger==3){((__repair_record_temp_s0*)obj)->trigger=0; nextState=2; if(D_8002D4B4==1){((__repair_record_temp_s1*)slideState)->state=nextState;gSlideLoopVoice=play_sound(0x1BA,obj+0x24,1);}} return; }
 case 2: { s32 nextState; objPosUp=((__repair_record_temp_s0*)obj)->slidePos;
 if(objPosUp<((__repair_record_temp_s1*)slideState)->endPos){newPos_2=objPosUp+gFrameDelta;((__repair_record_temp_s0*)obj)->slidePos=newPos_2;endPosTmp=((__repair_record_temp_s1*)slideState)->endPos;if(endPosTmp<newPos_2)((__repair_record_temp_s0*)obj)->slidePos=endPosTmp;
 } else if(gSlideLoopVoice!=-1){stop_sound_voice(gSlideLoopVoice);gSlideLoopVoice=-1;play_sound(0x1BB,obj+0x24,0);}
 if (((__repair_record_temp_s0*)obj)->trigger==3){((__repair_record_temp_s0*)obj)->trigger=0;if(D_8002D4B4==0){nextState=1;((__repair_record_temp_s1*)slideState)->state=nextState;gSlideLoopVoice=play_sound(0x1BA,obj+0x24,1);}} break; }
 }
}
