typedef struct Node
{
  struct Node *next;
  s32 key;
  u16 state;
  u16 size;
} Node;
extern Node *gAdpcmBookCacheList;
extern s32 D_8001E5AC;
extern s32 gAudioHeap[];
extern Node *alloc_from_heap(s32, s32, s32 *, s32, s32);
extern void get_dram_physical_address(void *);
extern void invalidate_cache_range(void *, int);
/**
 * Caches an ADPCM coefficient book (data pointer used as the key, plus its size) in a linked list of
 * 0x90-byte nodes from the audio heap: on a key hit it marks the node in-use (state 2), re-copies and
 * cache-invalidates only if the size changed, and returns its DRAM address; on a miss it reuses the
 * first free (state 0) node or allocates and prepends a new one (bumping the D_8001E5AC counter),
 * copies the book into the node at +0x10, and resolves its physical address.
 */
void cache_adpcm_book(s32 bookData, s32 bookSize)
{
  Node *node;
  Node *freeNode = NULL;
  void *bookDst;
  node = gAdpcmBookCacheList;
  while (node != NULL)
  {
    if (node->key == bookData)
    {
      node->state = 2;
      if (node->size != bookSize)
      {
        node->size = bookSize;
        bookDst = ((u8 *) node) + 0x10;
        memcpy(bookDst, bookData, bookSize);
        invalidate_cache_range(((u8 *) node) + 0x10, bookSize);
      }
      get_dram_physical_address(((u8 *) node) + 0x10);
      return;
    }
    if (node->state == 0)
    {
      freeNode = node;
    }
    node = node->next;
  }

  if (freeNode == NULL)
  {
    freeNode = alloc_from_heap(0, 0, gAudioHeap, 1, 0x90);
    freeNode->next = gAdpcmBookCacheList;
    gAdpcmBookCacheList = freeNode;
    D_8001E5AC += 1;
  }
  freeNode->key = bookData;
  freeNode->state = 2;
  freeNode->size = bookSize;
  ;
  memcpy(((u8 *) freeNode) + 0x10, bookData, bookSize);
  get_dram_physical_address(((u8 *) freeNode) + 0x10);
}


