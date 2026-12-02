extern s32 D_80036944;
extern f32 *D_8006A4FC;
extern s32 D_8006A510[];
extern f32 *D_80075568;
typedef struct { u8 pad[0x90]; s16 count; s16 best; } CandidateState;
extern CandidateState *D_8007AFF8;
extern s16 D_8007B270[];
extern s32 func_80240418(f32 *, f32 *, f32, s32);
extern f32 fabsf(f32);
void func_802918A0(void) {
  f32 __repair_entry_distance;
  f32 best_dist = *(f32 *)0x2157A4;
  f32 z_offset, radius, player[3], target[3], distance, *object;
  s16 i = 0, selected, key, id, next;
  s32 collision;
  if ((s16)D_8007AFF8->count >= 0) {
    z_offset = *(f32 *)0x2157A8;
    radius = *(f32 *)0x2157AC;
    key = selected;
    selected = D_8007AFF8->best;
    do {
      id = D_8007B270[i]; next = i + 1;
      if (id != key) {
        __repair_entry_distance = distance;
        object = (f32 *)((u8 *)D_80036944 + id * 0x34);
        player[0] = D_8006A4FC[9]; player[1] = D_8006A4FC[10]; player[2] = D_8006A4FC[11];
        target[0] = object[1]; target[1] = object[2] + z_offset; target[2] = object[3];
        distance = fabsf(player[0] - target[0]) + fabsf(player[2] - target[2]);
        do { do { do { do { if (__repair_entry_distance < best_dist) {
          func_80240418(player, target, *(s32 *)&radius, 3);
          collision = D_8006A510[0x78 / 4];
          if (collision == 1) {
            player[0] = D_80075568[9]; player[2] = D_80075568[11]; target[0] = object[1];
            player[1] = D_80075568[10]; target[1] = object[2] + z_offset; target[2] = object[3];
            func_80240418(player, target, *(s32 *)&radius, 3);
            best_dist = __repair_entry_distance;
            if (D_8006A510[0x78 / 4] == collision) D_8007AFF8->best = id;
          }
        } } while (0); } while (0); } while (0); } while (0);
      }
      i = next;
    } while ((s16)D_8007AFF8->count >= i);
  }
}
