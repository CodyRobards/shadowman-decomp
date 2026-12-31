typedef struct { void *firstBuffer; void *secondBuffer; } EffectBufferPair;
typedef struct { s32 headerWord0; s32 headerWord4; u8 pad8[0x18]; EffectBufferPair *bufferPair; u8 pad24[4]; } EffectBufferBlock;
typedef struct {
    u8 pad_0[0xC];
    EffectBufferBlock *bufferBlock;
    u8 pad_10[0xC];
    s32 soundHandle;
    u8 pad_20[0x18];
    f32 duration;
    u8 pad_3C[0xC];
    u8 colorRed, colorGreen, colorBlue;
    u8 pad_4B[5];
    u8 flags;
    u8 pad_51[3];
    u8 position[0x38];
    f32 angleDegrees;
    u8 pad_90[8];
    f32 signedRate;
} EffectNode;
s32 random_next();
void init_effect_lifetime(EffectNode *);
f32 random_offset(f32);
s32 play_sound_at(void *, s32, s16);
void *alloc_zeroed_block(s32, s32, s32);
void play_sound_by_index(EffectNode *, s32);
extern const s16 D_216C1A;

/**
 * Init hook for one effect node: initialises its lifetime, sets the
 * 0/180/255 tint bytes, a 200.0 duration, a random angle and a signed
 * rate, allocates a zeroed 0x330 block carved into a header, a buffer
 * pair and two 0x180 buffers (NULL block if allocation fails), then
 * starts sound index 0x29 and a looping-position sound whose handle
 * is stored on the node.
 */
void init_effect_node_with_buffer_pair(EffectNode *node) {
    u8 *bufferCursor;
    EffectBufferBlock *bufferBlock;

    init_effect_lifetime(node);
    node->colorRed = 0;
    node->colorGreen = 0xB4;
    node->colorBlue = 0xFF;
    node->flags |= 1;
    node->duration = 200.0f;
    node->angleDegrees = random_next() % 360;
    node->signedRate = random_offset(2.0f);
    if (node->signedRate < 0.0f) {
        node->signedRate -= 2.0f;
    } else {
        node->signedRate += 2.0f;
    }
    bufferCursor = alloc_zeroed_block(0x330, 2, 0);
    if (bufferCursor != NULL) {
        bufferBlock = (EffectBufferBlock *)bufferCursor;
        node->bufferBlock = bufferBlock;
        bufferCursor += sizeof(EffectBufferBlock);
        bufferBlock->bufferPair = (EffectBufferPair *)bufferCursor;
        bufferCursor += sizeof(EffectBufferPair);
        bufferBlock->bufferPair->firstBuffer = bufferCursor;
        bufferCursor += 0x180;
        bufferBlock->bufferPair->secondBuffer = bufferCursor;
        bufferBlock->headerWord4 = 0;
        bufferBlock->headerWord0 = 0;
    } else {
        node->bufferBlock = NULL;
    }

    play_sound_by_index(node, 0x29);
    node->soundHandle = play_sound_at(node->position, 0x7F, D_216C1A);
    node->flags |= 2;
}
