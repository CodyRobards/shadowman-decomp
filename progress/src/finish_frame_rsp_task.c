typedef struct { u32 w0, w1; } Gfx;
typedef struct {
  u32 type, flags;
  u32 ucode_boot, ucode_boot_size;
  u32 ucode, ucode_size;
  u32 ucode_data, ucode_data_size;
  u32 dram_stack, dram_stack_size;
  u32 output_buff, output_buff_size;
  u32 data_ptr, data_size;
  u32 yield_data_ptr, yield_data_size;
} RspTask;
extern Gfx *gDisplayListPosLayer2;
extern Gfx *gDisplayListPosLayer0;
extern Gfx *gDisplayListPos;
extern u32 gDisplayListLayer2Start;
extern u32 gDisplayListLayer1Start;
extern s32 gSystemFlags;
extern s32 D_80075F50;
extern RspTask D_8002C1C0[];
extern s32 gFrameBufferIndex;
extern u8 D_80046560[];
extern u8 D_80046630[];
extern u8 D_80047450[];
extern u8 D_800487E0[];
extern u8 D_80049C30[];
extern u8 D_8004A050[];
extern u8 D_8005281F[];
extern u8 D_8005342F[];
extern u32 gDisplayListLayer0Start;
extern u8 gFrameDisplayLists[][0x1888];
s32 alloc_display_list(s32);
#define DL(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (u32)(b); }
/**
 * Finishes a frame: appends end/branch display-list commands closing layers 2, 1 and 0, allocates one
 * more display-list chunk, then fills the current frame buffer's RSP task (aligned DRAM stack, boot
 * ucode and either the alternate microcode/data pair (flags gSystemFlags&2 or D_80075F50&0x10) or the
 * default pair, the frame display-list pointer/size, and the aligned yield buffer with size 0xC00).
 * Called at the end of frame rendering. Task fields are 32-bit RSP/DRAM addresses, hence uintptr_t.
 */
void finish_frame_rsp_task(void)
{
  RspTask *taskTable;
  RspTask *task;
  DL(gDisplayListPosLayer2++, 0xDF000000, 0);
  DL(gDisplayListPosLayer0++, 0xDE000000, gDisplayListLayer2Start);
  DL(gDisplayListPos++, 0xDF000000, 0);
  DL(gDisplayListPosLayer0++, 0xDE000000, gDisplayListLayer1Start);
  DL(gDisplayListPosLayer0++, 0xE9000000, 0);
  DL(gDisplayListPosLayer0++, 0xDF000000, 0);
  alloc_display_list(1);
  taskTable = D_8002C1C0;
  task = taskTable + gFrameBufferIndex;
  task->dram_stack = ((u32)(uintptr_t)D_8005342F >> 4) << 4;
  task->ucode_boot = (u32)(uintptr_t)D_80046560;
  task->ucode_boot_size = (u32)((uintptr_t)D_80046630 - (uintptr_t)D_80046560);
  if ((gSystemFlags & 2) || (D_80075F50 & 0x10)) {
    task->ucode = (u32)(uintptr_t)D_800487E0;
    task->ucode_data = (u32)(uintptr_t)D_8004A050;
  } else {
    task->ucode = (u32)(uintptr_t)D_80047450;
    task->ucode_data = (u32)(uintptr_t)D_80049C30;
  }
  {
    RspTask *taskTableBase = D_8002C1C0;
    RspTask *taskEntry;
    u32 *layer0Start;
    taskEntry = &taskTableBase[gFrameBufferIndex];
    layer0Start = &gDisplayListLayer0Start;
    taskEntry->data_ptr = (u32)(uintptr_t)gFrameDisplayLists[gFrameBufferIndex];
    taskEntry->data_size = (u32)(uintptr_t)gDisplayListPosLayer0 - *layer0Start;
    taskEntry->yield_data_ptr = ((u32)(uintptr_t)D_8005281F >> 4) << 4;
    taskEntry->yield_data_size = 0xC00;
  }
}
