typedef struct { s32 field_0; s32 field_4; s32 field_8; u8 pad_C[8]; s8 field_14; s8 field_15; u8 pad_16; s8 field_17; u8 pad_18; s8 field_19; u8 pad_1A[6]; s32 field_20; s32 field_24; void *field_28; void *field_2C; } Record;
extern s32 gCurrentActorEntry; extern void *gEffectNodeFreeList; extern void *gEffectNodeList; extern s32 D_8007BD8C;
extern s32 mem_block_free(s32); extern s32 retire_current_actor(void);
/**
 * Unlinks a sound/effect node from the active list (field at +0x2C is next, +0x28 is previous), frees
 * its two owned memory blocks at +0x20/+0x24 if set, retires the current actor when flag bit 0 is
 * clear, then pushes the node onto the free list and decrements the active node count.
 */
void free_sound_node(Record *node, s32 flags) {
 node->field_0=0; node->field_8=0; node->field_14=0; node->field_15=0; node->field_17=0; node->field_19=0;
 if ((flags&1)==0) { gCurrentActorEntry=node->field_4; retire_current_actor(); }
 if(node->field_20) mem_block_free(node->field_20); if(node->field_24) mem_block_free(node->field_24); node->field_20=0;
 if(node->field_2C==0) { gEffectNodeList=node->field_28; if(node->field_28) ((Record*)node->field_28)->field_2C=0; }
 else { ((Record*)node->field_2C)->field_28=node->field_28; if(node->field_28) ((Record*)node->field_28)->field_2C=node->field_2C; }
 node->field_28=gEffectNodeFreeList; gEffectNodeFreeList=node; D_8007BD8C--;
}
