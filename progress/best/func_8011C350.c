f64 func_8011C4D0(f64);
f64 func_8011C5E0(f64);
f64 func_8011C350(f64 x, f64 y)
{
  s32 n;
  f64 base;
  f64 result;
  f64 t;
  n = (s32) y;
  if ((x != (*((f64 *) 0x102B40))) && (y == (*((f64 *) 0x102B40))))
  {
    return *((f64 *) 0x102B48);
  }
  if (x == (*((f64 *) 0x102B50)))
  {
    return *((f64 *) 0x102B50);
  }
  if ((x < (*((f64 *) 0x102B50))) && (y != n))
  {
    return *((f64 *) 0x102B50);
  }
  if (y != n)
  {
    x = func_8011C4D0(y * func_8011C5E0(x));
  }
  else
  {
    f64 zc;
    (void)&zc;
    zc = *((f64 *) 0x102B58);
    if (zc < y)
    {
      f64 step_a1;
      f64 t1;
      do { step_a1 = *((f64 *) 0x102B60); } while (0);
      y -= step_a1;
      loop_goto_1:
      {
 base = x;
      do { while ((t1 = y, y -= step_a1, t1 != zc))
      {
        x *= base;
      } } while (0);
      }
      if (0)
      {
          goto loop_goto_1;
      }
    }
    else
    {
      f64 step_a2;
      step_a2 = *((f64 *) 0x102B68);
      result = step_a2;
      while ((t = y, y += step_a2, t != zc))
      {
        result /= x;
      }
      x = result;
    }
  }
  return x;
}
