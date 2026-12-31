s32 spawn_sprite(f32,f32,s32,s32);
s32 acquire_object(s32);
extern s32 gLoadedObject;
extern s32 gEffectColor;

/**
 * Acquires the object whose id is at descriptor+0x40 (stored to gLoadedObject) and, if
 * acquisition succeeded, spawns a sprite for it. It builds the stack-passed argument
 * block for spawn_sprite: the float at descriptor+0x20, the ROM float constant at
 * 0x2163C0, the four gEffectColor bytes, and the sprite word
 * gLoadedObject + 16 * (the float at descriptor+0x34 converted to u32 via the 0x2163C4
 * bias). It then calls spawn_sprite with the coords at descriptor+0x54/+0x58, the word
 * at +0x5C and the bits at +0x20. Called through a table (no direct callers).
 */
void acquire_and_spawn_sprite(void *descriptor) {
 f32 value,conversionBias;
 s32 object,index;
 s32 *loadedObjectPtr,*objectIdPtr;
 f32 indexFloat;
 struct { f32 f0,f1; s32 b0,b1,b2,b3,entry; } spriteArgs;
 objectIdPtr=(s32 *)((s8 *)descriptor+0x40);
 object=acquire_object(*objectIdPtr);
 loadedObjectPtr=&gLoadedObject; *loadedObjectPtr=object;
 if(object!=0) {
  spriteArgs.f0=*(f32 *)((s8 *)descriptor+0x20);
  spriteArgs.f1=*(f32 *)0x2163C0;
  spriteArgs.b0=*(u8 *)((s8 *)&gEffectColor);
  spriteArgs.b1=*(u8 *)((s8 *)&gEffectColor+1);
  spriteArgs.b2=*(u8 *)((s8 *)&gEffectColor+2);
  spriteArgs.b3=*(u8 *)((s8 *)&gEffectColor+3);
  indexFloat=*(f32 *)((s8 *)descriptor+0x34);
  {
   s32 *loadedObjectPtrAgain;
   value = indexFloat;
   conversionBias = *(f32 *)0x2163C4;
   loadedObjectPtrAgain = loadedObjectPtr;
   if (!(conversionBias <= value)) {
    index = (s32)value;
   } else {
    value -= conversionBias;
    index = (s32)value;
    index |= 0x80000000;
   }
   spriteArgs.entry = *loadedObjectPtrAgain + (index * 0x10);
  }
  spawn_sprite(*(f32 *)((s8 *)descriptor+0x54),*(f32 *)((s8 *)descriptor+0x58),*(s32 *)((s8 *)descriptor+0x5C),*(s32 *)((s8 *)descriptor+0x20));
 }
}
