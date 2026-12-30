typedef struct Node
{
  struct Node *next;
  s32 key;
  u16 state;
  u16 size;
} Node;
extern Node *D_8004DAD8;
extern s32 D_8001E5AC;
extern s32 D_8004DA70[];
extern Node *alloc_from_heap(s32, s32, s32 *, s32, s32);
extern void get_dram_physical_address(void *);
extern void invalidate_cache_range(void *, int);
void cache_adpcm_book(s32 arg0, s32 arg1)
{
  Node *node;
  Node *freeNode = NULL;
  void *dst;
  node = D_8004DAD8;
  while (node != NULL)
  {
    if (node->key == arg0)
    {
      node->state = 2;
      if (node->size != arg1)
      {
        node->size = arg1;
        dst = ((u8 *) node) + 0x10;
        memcpy(dst, arg0, arg1);
        invalidate_cache_range(((u8 *) node) + 0x10, arg1);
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
    freeNode = alloc_from_heap(0, 0, D_8004DA70, 1, 0x90);
    freeNode->next = D_8004DAD8;
    D_8004DAD8 = freeNode;
    D_8001E5AC += 1;
  }
  freeNode->key = arg0;
  freeNode->state = 2;
  freeNode->size = arg1;
  ;
  memcpy(((u8 *) freeNode) + 0x10, arg0, arg1);
  get_dram_physical_address(((u8 *) freeNode) + 0x10);
}


