#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
f32 func_8011BBC0(f32);
f32 func_8011BCC0(f32);
inline static const f32 inline_fn()
{
  return *((const f32 *) 0x102A18);
}

inline static const f32 inline_fn2()
{
  return *((const f32 *) 0x102A14);
}

f32 func_8011BA50(f32 x, f32 y)
{
  s32 n = (s32) y;
  f32 z;
f32 __repair_phase_z;
  f32 unit;
  if ((x != 0.0f) && (y == 0.0f))
  {
    return *((const f32 *) 0x102A10);
  }
  if (1)
  {
    if (x == 0.0f)
    {
      return 0.0f;
    }
    if ((x < 0.0f) && (y != ((f32) n)))
    {
      return 0.0f;
    }
  }
  if (((f64) y) != ((f64) n))
  {
    x = func_8011BBC0(y * func_8011BCC0(x));
  }
  else
    if (y > 0.0f)
  {
    f32 old1;
    unit = inline_fn2();
    y -= unit;
    z = x;
    while (((old1 = y, y -= unit, old1)) != 0.0f)
    {
      x *= z;
    }

  }
  else
  {
    f32 old2, next;
    f32 step = *((const f32 *) 0x102A18);
    __repair_phase_z = step;
    if ((next = y + step, old2 = y, y = next, old2) != 0.0f)
    {
      unit = 0.0f;
      do { __repair_phase_z /= x; } while (((next = y + step, old2 = y, y = next, old2)) != unit);
    }

    x = __repair_phase_z;
  }
  return x;
}




