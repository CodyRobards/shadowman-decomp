extern u16 gScreenWidth; extern u16 gScreenHeight;
extern s32 gSpriteListHead,gSpriteCurrentBlock,gSpriteNextRecord,gSpriteDlWords,D_800569D0,gBytesPerTexel;
extern s16 D_800569F0,D_800569F2;
void reset_sprite_queue_state(void) {
 gSpriteNextRecord=0; gSpriteCurrentBlock=0; gSpriteListHead=0; D_800569D0=0; gSpriteDlWords=4;
 D_800569F0=gScreenHeight*4; D_800569F2=gScreenWidth*4;
 *(f32 *)((s8 *)&gBytesPerTexel)=*(f32 *)0x200118;
 *(f32 *)((s8 *)&gBytesPerTexel+4)=*(f32 *)0x200124;
 *(f32 *)((s8 *)&gBytesPerTexel+8)=*(f32 *)0x20011C;
 *(f32 *)((s8 *)&gBytesPerTexel+12)=*(f32 *)0x200120;
}
