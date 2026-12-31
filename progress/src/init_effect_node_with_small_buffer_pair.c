typedef struct { void *firstBuffer; void *secondBuffer; } EffectBufferPair982C;
typedef struct {
  s32 headerWord0;
  s32 headerWord4;
  u8 pad8[0x18];
  EffectBufferPair982C *bufferPair;
  u8 pad24[4];
} EffectSmallBufferBlock;
typedef struct { u8 pad0[0x24]; EffectVec position; } Camera982C;
typedef struct {
  u8 pad0[0xC];
  EffectSmallBufferBlock *bufferBlock;
  u8 pad10[0xC];
  s32 soundHandle;
  u8 pad20[0x30];
  u8 flags;
  u8 pad51[3];
  u8 position[0xC];
  EffectVec copiedPosition;
  u8 pad6C[0x18];
  u8 pad84[4];
  f32 rotationY;
  u8 pad8C[4];
  f32 rotationStepX;
  f32 rotationStepY;
  f32 rotationStepZ;
} EffectSmallBufferNode;
void init_effect_lifetime(EffectSmallBufferNode *);
s32 random_next(void);
void *alloc_zeroed_block(s32, s32, s32);
f32 random_scaled(f32);
s32 play_sound_at(void *, s32, s16);
extern const s16 D_216C26;
extern Camera982C gCamera;

/**
 * Init hook for one effect node (the small-buffer sibling of
 * init_effect_node_with_buffer_pair): initialises its lifetime, zeroes
 * copiedPosition.x and rotationStep.x/.z, picks a random rotationY
 * (0-359) and a random-scaled rotationStepY, allocates a zeroed 0xA8
 * block carved into a header, a buffer pair and two 0x3C buffers
 * (NULL block if allocation fails), copies the camera position triple
 * into copiedPosition when flag bit 1 is set, then starts a positional
 * sound whose handle is stored on the node.
 */
void init_effect_node_with_small_buffer_pair(EffectSmallBufferNode *node)
{
  init_effect_lifetime(node);
  node->copiedPosition.x = node->rotationStepX = node->rotationStepZ = 0.0f;
  node->rotationY = random_next() % 360;
  node->rotationStepY = random_scaled(32.0f) + 24.0f;
  {
    u8 *bufferCursor;
    EffectSmallBufferBlock *bufferBlock;
    bufferCursor = alloc_zeroed_block(0xA8, 2, 0);
    if (bufferCursor != NULL) {
      bufferBlock = (EffectSmallBufferBlock *)bufferCursor;
      node->bufferBlock = bufferBlock;
      bufferCursor += 0x28;
      bufferBlock->bufferPair = (EffectBufferPair982C *)bufferCursor;
      bufferCursor += sizeof(EffectBufferPair982C);
      bufferBlock->bufferPair->firstBuffer = bufferCursor;
      bufferCursor += 0x3C;
      bufferBlock->bufferPair->secondBuffer = bufferCursor;
      bufferBlock->headerWord4 = 0;
      bufferBlock->headerWord0 = 0;
    } else {
      node->bufferBlock = NULL;
    }
  }
  if (node->flags & 2)
  {
    node->copiedPosition = gCamera.position;
  }
  node->soundHandle = play_sound_at(node->position, 0x7F, D_216C26);
}
