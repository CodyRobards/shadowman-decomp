typedef struct { s32 x[6]; } E;
extern struct { E tbl[2]; u8 pad0[0x1F4 - 0x30]; f32 a; f32 b; f32 c; u8 pad1[0x0C]; f32 d; f32 e; f32 f; } gScriptQueueState;
extern s32 gCameraSnapFrames;
char *func_802D3FF8(char *arg0)
{
  E *base = gScriptQueueState.tbl;
  f32 *p = (f32 *)&base[((s32 *)arg0)[1]];
  gScriptQueueState.a = p[2];
  gScriptQueueState.b = p[3];
  gScriptQueueState.c = p[4];
  gScriptQueueState.d = p[5];
  gScriptQueueState.e = p[6];
  gCameraSnapFrames = 2;
  gScriptQueueState.f = p[7];
  return arg0 + 8;
}

