extern s32 D_80030C58;
extern s32 D_80052770[];
extern s32 func_80109318(s32, void *, s32);
extern s32 func_8023B630(void *, void *, void *);
extern s32 func_8026E26C(s32);
extern s32 func_8026E2F4(s32);
void func_80258CB0(void *arg0)
{
  s32 count;
  s32 count_1;
  s32 count_2;
  u8 *s2 = *((u8 **) (((u8 *) arg0) + 8));
  s32 *s0 = *((s32 **) (s2 + 0x6C));
  s32 state = *s0;
  switch (state)
  {
    case 0:
    {
      s32 *entry = *((s32 **) (((*((s8 *) (s2 + 0x71))) << 2) + D_80030C58));
      s32 node = *entry;
      do { do { do { if (node != 0)
      {
        count_1 = s0[1];
        if (count_1 == 0)
        {
          while ((node != 0) && (count_1 == 0))
          {
            if ((*((s16 *) (node + 0x14))) == 0x216)
            {
              s0[1] = node;
            }
            node = *((s32 *) node);
            count_2 = s0[1];
          }

        }
        if (s0[1] != 0)
        {
          s0[0] = 1;
        }
      } } while (0); } while (0); } while (0);
      if (s0[0] == 1)
      {
        *((f32 *) (s0 + 2)) = *((f32 *) (s2 + 0x18));
        if (func_8026E2F4(0x9A) != 0)
        {
          *((f32 *) (s2 + 0x18)) = 0.0f;
          s0[0] = 4;
          func_8023B630(s2 + 0x18, s2 + 0x34, s2 + 0x24);
        }
      }
      return;
    }

    case 1:
      if ((*((s16 *) (s2 + 0x7A))) == state)
    {
      s0[0] = 2;
      *((f32 *) (s0 + 4)) = 0.0f;
      func_80109318(0x1CC, s2 + 0x24, 0);
    }
      return;

    case 2:
    {
      count = D_80052770[1];
      if (count != 0)
      {
        f32 *a = (f32 *) (s0 + 4);
        f32 step = *((f32 *) (s2 + 0x18));
        do
        {
          *a += (-step) * (*((f32 *) 0x203854));
          step = (*((f32 *) (s2 + 0x18))) + (*a);
          *((f32 *) (s2 + 0x18)) = step;
          if (step < (*((f32 *) 0x203858)))
          {
            continue;
          }
          if ((*((f32 *) 0x203858)) <= step)
          {
            s1:
            count--;

            do
            {
              *((s16 *) ((*((s32 *) ((*((s32 *) (s0 + 1))) + 8))) + 0x7A)) = 1;
              *a = (-(*a)) * (*((f32 *) 0x20385C));
              s0[0] = 3;
            }
            while (0);
            do
            {
              func_8026E26C(0x9A);
            }
            while (0);
          }
          count--;
        }
        while (count != 0);
      }
      func_8023B630(s2 + 0x18, s2 + 0x34, s2 + 0x24);
      return;
    }

    case 3:
    {
      count = D_80052770[1];
      if (count != 0)
      {
        f32 step = *((f32 *) (s2 + 0x18));
        f32 *a = (f32 *) (s0 + 4);
        loop_0:
        {
          *a += (-step) * (*((f32 *) 0x203864));
          do
          {
            *a *= *((f32 *) 0x203864);
            step = (*((f32 *) (s2 + 0x18))) + (*a);
            *((f32 *) (s2 + 0x18)) = step;
          }
          while (0);
          if (fabs((f64) step) < (*((f64 *) 0x203868)))
          {
            count--;
            if (fabs((f64) (*a)) < (*((f64 *) 0x203870)))
            {
              *((f32 *) (s2 + 0x18)) = 0.0f;
              s0[0] = 4;
            }
            else
            {
              goto s1;
            }
          }
          else
          {
            count--;
          }
        }

        if (count != 0)
        {
          goto loop_0;
        }
      }
      func_8023B630(s2 + 0x18, s2 + 0x34, s2 + 0x24);
      return;
    }

  }

}

