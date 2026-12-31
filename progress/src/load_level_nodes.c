typedef struct
{
  s32 magic;
  s32 version;
  u32 count;
  s32 reserved;
  u32 countCopy;
} NodeFileHeader;
typedef struct
{
  u32 flags;
  u8 pad4[0x20];
  s32 ids[4];
} NodeEntry;
extern NodeFileHeader gNodesHeader;
extern NodeEntry *gNodes;
extern u8 gNodeFileMagic[];
s32 init_stream_reader(s32 *, s32);
u32 read_stream_bytes(void *, s32, u32, s32);
s32 bounded_byte_compare(void *, void *, s32);
s32 close_stream(s32);
s32 mem_block_alloc_zeroed(s32, s32, s32);
s32 mem_block_free(s32);
void level_node_links_to_index(s32, u32);

/**
 * Loads a level's node file and prepares the node graph.
 *
 * The file is opened from the resource table and its 20-byte header is
 * checked: the magic must match gNodeFileMagic and the version must be 1.
 * The count entries of 52 bytes each are loaded into gNodes. Each node's
 * four link ids are then compacted so real ids come first and the empty
 * (-1) slots sink to the end, swapping the matching bits of the node's
 * flags along with each move. Finally every link is checked for a
 * back-reference. Returns 1 on success, 0 on any failure.
 */
s32 load_level_nodes(s32 *arg0, s16 arg1)
{
  s32 stream;
  u32 nodeIndex;
  s32 index;
  s32 didSwap;
  s32 tmpId;
  NodeEntry *node;
  stream = init_stream_reader(arg0, arg1);
  if (stream == 0)
  {
    return 0;
  }
  {
    index = read_stream_bytes(&gNodesHeader, 0x14, 1, stream);
    if (((index != 1) || (bounded_byte_compare(&gNodesHeader, gNodeFileMagic, 4) != 0)) || (gNodesHeader.version != 1))
    {
      close_stream(stream);
      return 0;
    }
    gNodesHeader.countCopy = gNodesHeader.count;
    gNodes = (NodeEntry *) mem_block_alloc_zeroed(gNodesHeader.count * 0x34, 2, 0);
    if (read_stream_bytes(gNodes, 0x34, gNodesHeader.count, stream) != gNodesHeader.count)
    {
      do
      {
        close_stream(stream);
      }
      while (0);
      mem_block_free((s32) gNodes);
      gNodes = NULL;
      return 0;
    }
    close_stream(stream);
    {
        u32 i_1;
        for (i_1 = 0; i_1 < gNodesHeader.count; i_1++)
        {
          node = &gNodes[i_1];
          do
          {
            didSwap = 0;
            {
                s32 j_1;
                for (j_1 = 0; j_1 < 3; j_1++)
                {
                  if ((node->ids[j_1] == (-1)) && (node->ids[j_1 + 1] != node->ids[j_1]))
                  {
                    tmpId = node->ids[j_1];
                    node->ids[j_1] = node->ids[j_1 + 1];
                    node->ids[j_1 + 1] = tmpId;
                    {
                      u32 maskA = 1 << j_1;
                      u32 maskB = 1 << (j_1 + 1);
                      u32 bitA = node->flags & maskA;
                      u32 bitB = node->flags & maskB;
                      didSwap = 1;
                      node->flags = ((node->flags & (~(maskA | maskB))) | (bitA << 1)) | (bitB >> 1);
                    }
                  }
                }
            }

          }
          while (didSwap == 1);
        }
    }

    for (nodeIndex = 0; nodeIndex < gNodesHeader.count; nodeIndex++)
    {
      for (index = 0; index < 4; index++)
      {
        if (gNodes[nodeIndex].ids[index] != (-1))
        {
          level_node_links_to_index(gNodes[nodeIndex].ids[index], nodeIndex);
        }
      }

    }

    return 1;
  }
  return 0;
}
