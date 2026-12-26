s32 func_8011365C();
s32 func_8021D4C0();
void *func_8021E344();
s32 func_8021E3BC();
s32 func_802228F0();
s32 func_80225910();
s32 func_802259B0();
s32 func_80225A50();
extern void *D_8005387C;
extern void *D_80056998;
extern void *D_800569A4;
extern char D_80058EA8[];
extern void *D_8005EA2C;
void func_80222D10(s32 arg0, s32 arg1, s32 arg2, u8 *tex, void *arg4)
{
  typedef struct { u32 w0, w1; } Command;
  Command *dl, *cmd;
  s32 width, dxtDivisor, dxtNumerator, count;
  s32 sp10[16];
  f32 sp50[3];
  f32 sp60[3];
  void *sp70;
  s32 *var_a0_3;
  f32 temp_ft0;
  f32 temp_ft0f;
  f32 temp_ft1;
  f32 temp_fv1f;
  char *var_a3;
  s32 temp_a0_3;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s32 temp_a1;
  s32 temp_lo;
  register s32 temp_lo_2;
  s32 temp_s4;
  s32 temp_t0;
  s32 temp_t2;
  s32 temp_t5;
  s32 temp_v0_2;
  s32 temp_v0_3;
  s32 temp_v1;
  s32 temp_v1_2;
  s32 var_a0;
  s32 var_a0_4;
  s32 var_a0_5;
  s32 var_s5;
  s32 var_t1;
  s32 var_v0;
  s32 var_v0_2;
  s32 var_v1;
  s32 var_v1_2;
  u32 temp_a1_2;
  u32 temp_t4;
  u32 var_a1;
  u8 temp_a0_2;
  u8 temp_a0_4;
  u8 temp_a3;
  void *temp_s0;
  void *temp_s0_10;
  void *temp_s0_11;
  void *temp_s0_12;
  void *temp_s0_13;
  void *temp_s0_14;
  void *temp_s0_15;
  void *temp_s0_16;
  void *temp_s0_2;
  void *temp_s0_3;
  void *temp_s0_4;
  void *temp_s0_5;
  void *temp_s0_6;
  void *temp_s0_7;
  void *temp_s0_8;
  void *temp_s0_9;
  void *temp_v0;
  void *var_a0_6;
  s32 var_a2;
  s32 noPairs;
  s32 pairLimit;

  if (arg1 != 0)
  {
    var_s5 = arg1 / arg2;
    var_a0 = 0x10;
    if (tex[0] == 1)
    {
      var_a0 = 0xA;
    }
    temp_lo_2 = (0x20 / arg2) & 0xFFFF;
    temp_lo_2 *= arg2;
    temp_v1 = temp_lo_2 & 0xFFFF;
    temp_a1 = var_a0 + (((s32) ((arg1 + temp_v1) - 1)) / temp_v1);
    var_a0 = temp_a1;
    if (arg2 >= 4)
    {
      var_a0 = temp_a1 + (var_s5 * ((((s32) (((s32) arg2) - ((s32) 4))) / 2) + 1));
    }
    if (arg2 & 1)
    {
      var_a0 += var_s5;
    }
    dl = func_8021E344(var_a0 & 0xFFFF, temp_a1);
    sp70 = dl;
    if (dl != NULL)
    {
      temp_v0_2 = func_8021D4C0();
      if (temp_v0_2 == 0)
      {
        func_8021E3BC(sp70);
        return;
      }
      if (arg4 != NULL)
      {
        sp60[0] = *((f32 *) (((s8 *) D_8005EA2C) + 0x60));
        sp60[1] = *((f32 *) (((s8 *) D_8005EA2C) + 0x64));
        sp60[2] = *((f32 *) (((s8 *) D_8005EA2C) + 0x68));
        temp_fv1f = *((f32 *) (((s8 *) arg4) + 0));
        temp_a0_6 = (u32) (D_8005EA2C + 0x3C);
        temp_ft1 = *((f32 *) (((s8 *) arg4) + 4));
        temp_ft0f = *((f32 *) (((s8 *) arg4) + 8));
        temp_ft0 = ((temp_fv1f * (*((f32 *) (((s8 *) D_8005EA2C) + 0x3C)))) + (temp_ft1 * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 4))))) + (temp_ft0f * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 8))));
        sp50[0] = temp_ft0;
        sp50[1] = ((temp_fv1f * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 0xC)))) + (temp_ft1 * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 0x10))))) + (temp_ft0f * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 0x14))));
        sp50[2] = ((temp_fv1f * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 0x18)))) + (temp_ft1 * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 0x1C))))) + (temp_ft0f * (*((f32 *) (((s8 *) ((void *) temp_a0_6)) + 0x20))));
        *((f32 *) (((s8 *) D_8005EA2C) + 0x60)) += temp_ft0;
        *((f32 *) (((s8 *) D_8005EA2C) + 0x64)) += sp50[1];
        *((f32 *) (((s8 *) D_8005EA2C) + 0x68)) += sp50[2];
        if (func_802228F0(((void *) temp_a0_6), sp10) == 0) return;
        {
          *((f32 *) (((s8 *) D_8005EA2C) + 0x60)) = sp60[0];
          *((f32 *) (((s8 *) D_8005EA2C) + 0x64)) = sp60[1];
          *((f32 *) (((s8 *) D_8005EA2C) + 0x68)) = sp60[2];
          func_8011365C(sp10, temp_v0_2);
        }
      }
      else
      {
        func_8011365C(D_80058EA8, temp_v0_2);
      }
      {



#define EMIT(a, b) do { cmd = dl++; cmd->w0 = (a); cmd->w1 = (b); } while (0)
#define TILE_FLAGS (((tex[7] & 15) << 14) | ((((u32 *)tex)[1] >> 4) & 0xF0))
#define TILE_SIZE ((((tex[4] - 1) * 4 & 0xFFF) << 12) | ((tex[5] - 1) * 4 & 0xFFF))

        EMIT(0xDA380000, temp_v0_2);
        if (tex[0] == 1)
        {
          Command *loadTile = dl++;
          Command *renderTile = dl++;
          Command *size = dl++;
          Command *image;
          Command *sync;
          Command *block;
          loadTile->w0 = 0xF5180000;
          loadTile->w1 = 0x07000000 | ((tex[7] & 15) << 14) | ((((u32 *)tex)[1] >> 4) & 0xF0);
          { u32 word = 0xF5180000 | (((u32)(tex[4] * 2 + 7) >> 3) << 9);
          image = dl++; sync = dl++;
          renderTile->w0 = word; }
          renderTile->w1 = TILE_FLAGS;
          block = dl++;
          size->w0 = 0xF2000000; size->w1 = TILE_SIZE;
          image->w0 = 0xFD180000; image->w1 = ((u32 *)tex)[3];
          sync->w0 = 0xE6000000; sync->w1 = 0;
          
          block->w0 = 0xF3000000;
          width = tex[4];
          dxtDivisor = (u32)width >> 1;
          dxtNumerator = dxtDivisor > 0 ? dxtDivisor + 0x7FF : 0x800;
          count = width * tex[5] - 1;
          if (count >= 0x800) count = 0x7FF;
          {
            u32 blockFlags = ((count & 0xFFF) << 12) | 0x07000000;
            u32 blockWord;
            if (dxtDivisor > 0) {
              blockWord = blockFlags | (dxtNumerator / dxtDivisor);
            } else {
              blockWord = blockFlags | dxtNumerator;
            }
            block->w1 = blockWord;
          }
        }
        else
        {
          Command *loadTile = dl++;
          Command *renderTile = dl++;
          Command *size = dl++;
          Command *palette = dl++;
          Command *image;
          Command *sync;
          Command *block;
          u32 paletteW0 = 0xF5000100;
          u32 loadW0 = 0xF5100000;
          image = dl++;
          loadTile->w0 = loadW0;
          loadTile->w1 = 0x07000000 | ((tex[7] & 15) << 14) | ((((u32 *)tex)[1] >> 4) & 0xF0);
          sync = dl++;
          renderTile->w0 = 0xF5000000 | (((u32)((tex[4] >> 1) + 7) >> 3) << 9);
          renderTile->w1 = TILE_FLAGS;
          size->w0 = 0xF2000000; size->w1 = TILE_SIZE;
          palette->w1 = 0x06000000;
          palette->w0 = paletteW0;
          block = dl++;
          image->w0 = 0xFD100000; image->w1 = ((u32 *)tex)[3];
          sync->w0 = 0xE6000000; sync->w1 = 0;
          
          block->w0 = 0xF3000000;
          width = tex[4];
          dxtDivisor = (u32)width >> 4;
          dxtNumerator = dxtDivisor != 0 ? dxtDivisor + 0x7FF : 0x800;
          count = ((width * tex[5] + 3) >> 2) - 1;
          if (count >= 0x800) count = 0x7FF;
          {
            u32 word = ((count & 0xFFF) << 12) | 0x07000000 |
              (dxtDivisor != 0 ? dxtNumerator / dxtDivisor : dxtNumerator);
            Command *pipe = dl++;
            Command *paletteImage = dl++;
            Command *paletteSync = dl++;
            Command *tlut = dl++;
            block->w1 = word;
            pipe->w0 = 0xE7000000; pipe->w1 = 0;
            paletteImage->w0 = 0xFD100000; paletteImage->w1 = ((u32 *)tex)[2];
            paletteSync->w0 = 0xE6000000; paletteSync->w1 = 0;
            tlut->w0 = 0xF0000000; tlut->w1 = 0x0603C000;
          }
        }

#undef TILE_SIZE
#undef TILE_FLAGS
#undef EMIT
        var_t1 = temp_lo_2;
        if (var_s5-- != 0)
        {
          u32 vertexOpcode;
          temp_t4 = (u16)var_t1;
          vertexOpcode = 0x01000000;
          temp_s4 = ((var_t1 & 0xFF) << 0xC) | (((temp_t4 & 0x7F) * 2) | vertexOpcode);
          temp_t5 = arg2 - 3;
          noPairs = temp_t5 < 1;
          var_a3 = (char *)dl - 4;
          do
          {
            if (((u32) (var_t1 & 0xFFFF)) >= temp_t4)
            {
              if (arg1 < ((s32) temp_t4))
              {
                var_a3 += 8;
                dl++;
                *((s32 *) (((s8 *) var_a3) + (-4))) = (s32) (((arg1 & 0xFF) << 0xC) | (((arg1 & 0x7F) * 2) | vertexOpcode));
              }
              else
              {
                var_a3 += 8;
                dl++;
                *((s32 *) (((s8 *) var_a3) + (-4))) = temp_s4;
              }
              *((s32 *) var_a3) = arg0;
              var_t1 = 0;
            }
            var_a2 = 1;
            pairLimit = temp_t5; if (!noPairs)
            {
              temp_t2 = var_t1 & 0xFFFF;
              temp_t0 = (((u32)temp_t2 << 1) & 0xFF) << 0x10;
              var_a1 = (u32) ((char *)dl - 4);
              do
              {
                var_a1 += 8;
                var_a3 += 8;
                dl++;
                temp_a0_6 = ((s32) var_a2) & 0xFFFF;
                var_a2 += 2;
                temp_a0_7 = temp_t2 + temp_a0_6;
                temp_a0_5 = temp_t0 | ((temp_a0_7 << 9) & 0xFE00);
                temp_v0_3 = ((temp_a0_7 + 1) * 2) & 0xFF;
                temp_a0_5 |= temp_v0_3;
                temp_a0_5 |= 0x06000000;
                *((s32 *) (((s8 *) var_a1) + 0)) = (s32) ((temp_t0 | (temp_v0_3 << 8)) | (((temp_a0_7 + 2) * 2) & 0xFF));
                *((s32 *) (((s8 *) var_a1) + (-4))) = temp_a0_5;
              }
              while (pairLimit >= (var_a2 & 0xFFFF));
            }
            temp_v1_2 = var_t1 & 0xFFFF;
            if (arg2 & 1)
            {
              var_a3 += 8;
              dl++;
              *((s32 *) (((s8 *) var_a3) + (-4))) = (s32) ((((((temp_v1_2 * 2) & 0xFF) << 0x10) | ((((s32) (temp_v1_2 + (((s32) var_a2) & 0xFFFF))) << 9) & 0xFE00)) | (((((s32) (temp_v1_2 + (((s32) var_a2) & 0xFFFF))) + 1) * 2) & 0xFF)) | 0x05000000);
              *((s32 *) (((s8 *) var_a3) + 0)) = 0;
            }
            arg1 -= arg2;
            var_t1 += arg2;
            arg0 += arg2 * 0x10;
          }
          while (var_s5-- != 0);
        }
        *((s32 *) (((s8 *) dl) + 0)) = 0xD8380002;
        *((s32 *) (((s8 *) dl) + 4)) = 0x40;
        *((s32 *) (((s8 *) dl) + 8)) = 0xDF000000;
        *((s32 *) (((s8 *) (dl + 1)) + 4)) = 0;
        switch (tex[0])
        {
          case 0:
            func_80225910(9);
            var_a0_6 = D_8005387C;
            D_8005387C += 8;
            break;
          case 1:
            func_802259B0(0x12);
            var_a0_6 = D_80056998;
            D_80056998 += 8;
            break;
          case 2:
            func_80225A50(0x24);
            var_a0_6 = D_800569A4;
            D_800569A4 += 8;
            break;
          default:
            return;
        }
        *((s32 *) (((s8 *) var_a0_6) + 0)) = 0xDE000000;

        *((s32 **) (((s8 *) var_a0_6) + 4)) = sp70;
      }
    }
  }
}


