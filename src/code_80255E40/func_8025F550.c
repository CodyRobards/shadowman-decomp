#include "common_code_80255E40.h"

typedef struct 
{
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} MenuColor;
typedef struct 
{
  u8 unk00[2];
  u8 enabled;
  u8 statsIndex;
  u8 *labels[6];
} MenuEntry;
extern MenuColor D_20B328;
extern u8 D_100F80[];
extern u8 D_20B32C[];
extern u8 D_20B3BC[];
extern u8 D_20B3C4[];
extern MenuEntry D_800309F0[];
extern u8 D_80030610[][2];
extern u8 D_80030BD0;
extern u8 *D_80030C34[];
extern u8 D_8004AE08[];
extern u8 D_8004AE18[];
extern u8 D_80074C30;
extern u8 D_80074C31;
extern u8 D_80074C37;
extern u8 D_80074C38;
extern u8 D_80074C39;
extern u8 D_8007DC06;
extern u16 D_80075F48;
extern s32 D_8002C11C;
extern s32 *D_80074C24;
extern s32 D_80074C28;
extern s32 D_80074C2C;
extern f32 D_8002D200;
extern f32 D_8002D204;
void func_80104980(s32, s32, s32, s32);
s32 func_801186D0(u8 *, u8 *, ...);
void func_80221CE8(u8 *, u8 *, s32, s16, u8, MenuColor, f32, f32);
void func_8021F8CC(f32, f32, f32, f32, f32, f32, s16, s16, s32, s32, u16, u16, u8, u8, u8, u8);

void func_8025F550(void)
{
  u8 buf[256];
  MenuColor color = D_20B328;
  s32 item;
  s32 row;
  s32 col;
  s32 icon;
  func_8021F8CC(0.0f, 0.0f, 0.0f, 0.0f, D_8002D200, D_8002D204, 320, 240, D_8002C11C + 0x200, D_8002C11C, 0, 1, 255, 255, 255, 255);
  if (D_80074C39 < 17) {
    if (D_800309F0[D_80074C39].enabled) {
      func_80221CE8(D_100F80, D_800309F0[D_80074C39].labels[D_8007DC06], 160, 194, 2, color, 1.0f, 1.0f);
      func_801186D0(buf, D_20B32C, D_80030610[D_800309F0[D_80074C39].statsIndex][1]);
      func_80221CE8(D_100F80, buf, 207, 188, 2, color, 1.0f, 1.0f);
      func_801186D0(buf, D_20B32C, D_80030610[D_800309F0[D_80074C39].statsIndex][0]);
      func_80221CE8(D_100F80, buf, 220, 210, 2, color, 1.0f, 1.0f);
    }
  } else if (D_80074C39 == 19) {
    func_80221CE8(D_100F80, D_80030C34[D_8007DC06], 160, 194, 2, color, 1.0f, 1.0f);
  }
  func_801186D0(buf, D_20B3BC, D_80075F48);
  func_80221CE8(D_100F80, buf, 233, 188, 0, color, 1.0f, 1.0f);
  func_80221CE8(D_100F80, D_20B3C4, 246, 210, 0, color, 1.0f, 1.0f);
  item = 0;
  for (row = 0; row < 5; row++) {
    for (col = 0; col < 4; col++, item++) {
      if ((u32) item >= 17) goto draw_cursor;
      if (D_800309F0[item].enabled) {
        icon = item;
        if (item == 0 && D_80030BD0) icon = 17;
        if (item == D_80074C39) {
          if (icon != D_80074C30) {
            D_80074C30 = icon;
            if (D_80074C31) D_80074C28 -= D_80074C2C;
            else D_80074C28 += D_80074C2C;
            D_80074C31 ^= 1;
            func_80104980(D_80074C30 + 0x4d, D_80074C28, (s32) D_8004AE08, (s32) D_8004AE18);
          }
          func_8021F8CC(184.0f, 108.0f, 0.0f, 0.0f, D_8002D200, D_8002D204, 104, 70, D_80074C28 + 0x200, D_80074C28, 0, 1, 255, 255, 255, 255);
        }
        func_8021F8CC(col * 28 + 180, row * 17 + 19, 0.0f, 0.0f, D_8002D200, D_8002D204, 24, 18, D_80074C24[icon] + 0x200, D_80074C24[icon], 0, 1, 255, 255, 255, 255);
      }
    }
  }
draw_cursor:
  func_8021F8CC(D_80074C37 * 28 + 179, D_80074C38 * 17 + 17, 0.0f, 0.0f, D_8002D200, D_8002D204, 32, 20, D_80074C24[18] + 0x20, D_80074C24[18], 0, 0, 255, 255, 255, 255);
}
