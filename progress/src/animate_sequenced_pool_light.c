s32 is_light_sphere_visible(void *);
void accumulate_light_shades(void *);
void deactivate_light_pool_entry(void);
extern s32 gFrameCount;
extern f32 D_80202418;

void animate_sequenced_pool_light(u8 *arg0)
{
  u16 cnt;
  s16 idx;
  u8 *tbl;

  if (*(s32 *)(arg0 + 0x30) != gFrameCount) {
    deactivate_light_pool_entry();
    return;
  }
  cnt = *(u16 *)(arg0 + 0x42) - 1;
  *(u16 *)(arg0 + 0x42) = cnt;
  if ((s32)((u32)cnt << 16) <= 0) {
    idx = *(s16 *)(arg0 + 0x40) + 1;
    *(s16 *)(arg0 + 0x40) = idx;
    *(u16 *)(arg0 + 0x42) = *(u16 *)(arg0 + 0x50);
    tbl = *(u8 **)(arg0 + 0x44);
    if (tbl[idx] == 0) {
      *(s16 *)(arg0 + 0x40) = 0;
    }
    *(f32 *)(arg0 + 0x18) = (f32)((s32)*(u8 *)(*(u8 **)(arg0 + 0x44) + *(s16 *)(arg0 + 0x40)) - 0x30) * *(f32 *)0x00202418;
  }
  if (is_light_sphere_visible(arg0) != 0) {
    accumulate_light_shades(arg0);
  }
}

