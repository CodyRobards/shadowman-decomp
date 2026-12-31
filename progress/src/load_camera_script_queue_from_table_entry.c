typedef struct { s32 x[6]; } E;
extern struct { E tbl[2]; u8 pad0[0x1F4 - 0x30]; f32 a; f32 b; f32 c; u8 pad1[0x0C]; f32 d; f32 e; f32 f; } gScriptQueueState;
extern s32 gCameraSnapFrames;
/**
 * Camera script step (called through a dispatch table, like its neighbour execute_camera_script_command):
 * the step's second word indexes the 0x18-byte entries at the head of gScriptQueueState. The six
 * floats at entry +8..+0x1C are copied into the script queue state's vectors at +0x1F4 (a/b/c) and
 * +0x20C (d/e/f), the camera snaps for 2 frames (gCameraSnapFrames = 2), and the next step (step + 8)
 * is returned.
 */
char *load_camera_script_queue_from_table_entry(char *step)
{
  E *table = gScriptQueueState.tbl;
  f32 *entryFloats = (f32 *)&table[((s32 *)step)[1]];
  gScriptQueueState.a = entryFloats[2];
  gScriptQueueState.b = entryFloats[3];
  gScriptQueueState.c = entryFloats[4];
  gScriptQueueState.d = entryFloats[5];
  gScriptQueueState.e = entryFloats[6];
  gCameraSnapFrames = 2;
  gScriptQueueState.f = entryFloats[7];
  return step + 8;
}

