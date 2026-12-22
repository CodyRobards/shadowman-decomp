typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} EffectVec;
typedef struct 
{
  s32 phase[256];
  s32 speed[256];
  EffectVec velocity[256];
  EffectVec rotation[256];
  EffectVec origin;
  s32 field200C;
  s32 age;
  s32 count;
} EffectState;
extern u32 *D_8002C1B0;
extern u8 D_8007B340[];
extern f32 D_80075568[];
u32 *func_80296738(s32);
void func_80234B70(f32 *);
void func_80239AEC(f32 *, f32 *);
void func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, u32 *);
void func_80294F10(EffectState *state, EffectVec *positions, s32 limit, s32 count)
{
  EffectVec offset;
  EffectVec delta;
  EffectVec point;
  EffectVec velocity;
  f32 matrix[3][3];
  EffectVec *position;
  EffectVec *position_1;
  s32 i;
  s32 i_1;
  s32 *phase;
  u32 *packet_1;
  u32 *packet_2;
  u32 *packet_3;
  volatile f64 pad;

  D_8002C1B0 = func_80296738(0x17);
  if (D_8002C1B0 != 0)
  {
    if (state->age < limit)
    {
      f32 fraction;
      f32 size;
      fraction = *((f32 *) 0x215860);
      size = *((f32 *) 0x215864);
      position_1 = positions;
      do
      {
        delta.x = (state->origin.x - position_1->x) * fraction;
        delta.y = (state->origin.y - position_1->y) * fraction;
        delta.z = (state->origin.z - position_1->z) * fraction;
        offset = delta;
        func_80234B70(&offset.x);
        offset.x *= (f32) state->age;
        offset.y *= (f32) state->age;
        offset.z *= (f32) state->age;
        i = count - 1;
        if (i >= 0)
        {
          EffectVec *start;
          start = position_1;
          phase = (s32 *)((i * (s32)sizeof(s32)) + (s32)state);
          loop_0:
          {
            do
            {
              s32 next_phase;
              point = *start;
              point.x += (delta.x * ((f32) (*phase))) - offset.x;
              point.y += (delta.y * ((f32) (*phase))) - offset.y;
              point.z += (delta.z * ((f32) (*phase))) - offset.z;
              next_phase = (*phase) + phase[256];
              packet_1 = D_8002C1B0;
              *phase = next_phase & 0x1FF;
              if (packet_1 != 0)
              {
                func_8021E990(point.x, point.y, point.z, size, size, *((f32 *) 0x215868), D_8007B340[0], D_8007B340[1], D_8007B340[2], D_8007B340[3], packet_1);
              }
            }
            while (0);
            --i;
            --phase;
          }
          if (i >= 0)
          {
            goto loop_0;
          }
        }
        ++position_1;
      }
      while (((s32) position_1) < ((s32) (positions + 4)));
    }
    else
    {
      s32 remaining;
      remaining = state->count;
      if (remaining >= 193)
      {
        s32 size;
        f32 fraction;
        do { size = (remaining - 192) / 2; } while (0);
        fraction = *((f32 *) 0x21586C);
        position = positions;
        do
        {
          delta.x = (state->origin.x - position->x) * fraction;
          delta.y = (state->origin.y - position->y) * fraction;
          delta.z = (state->origin.z - position->z) * fraction;
          offset = delta;
          func_80234B70(&offset.x);
          offset.x *= (f32) state->age;
          offset.y *= (f32) state->age;
          offset.z *= (f32) state->age;
          i = count - 1;
          if (i >= 0)
          {
            EffectVec *start;
            start = position;
            phase = (s32 *)((i * (s32)sizeof(s32)) + (s32)state);
            loop_1:
            {
              do
              {
                s32 next_phase;
                point.x = (start->x + (delta.x * ((f32) (*phase)))) - offset.x; point.y = (start->y + (delta.y * ((f32) (*phase)))) - offset.y; point.z = (start->z + (delta.z * ((f32) (*phase)))) - offset.z;
                next_phase = (*phase) + phase[256];
                packet_2 = D_8002C1B0;
                *phase = next_phase & 0x1FF;
                if (packet_2 != 0)
                {
                  f32 extent;
                  extent = (f32) size;
                  func_8021E990(point.x, point.y, point.z, extent, extent, *((f32 *) 0x215870), D_8007B340[0], D_8007B340[1], D_8007B340[2], D_8007B340[3], packet_2);
                }
              }
              while (0);
              --i;
              --phase;
            }

            if (i >= 0)
            {
              goto loop_1;
            }
          }
          ++position;
        }
        while (((s32) position) < ((s32) (positions + 4)));
      }
    }
    i_1 = 0;
    if (state->count > 0)
    {
      f32 size;
      f32 *origin;
      const u8 *color;
      origin = D_80075568;
      size = *((f32 *) 0x215874);
      color = D_8007B340;
      do
      {
        func_80239AEC(&state->rotation[i_1].x, &matrix[0][0]);
        state->rotation[i_1].x += *((f32 *) 0x215878);
        state->rotation[i_1].y += *((f32 *) 0x21587C);
        state->rotation[i_1].z += *((f32 *) 0x215880);
        do
        {
          velocity = state->velocity[i_1];
          velocity.x *= (f32) state->age;
          velocity.y *= (f32) state->age;
          velocity.z *= (f32) state->age;
          point.x = ((velocity.x * matrix[0][0]) + (velocity.y * matrix[0][1])) + (velocity.z * matrix[0][2]);
          point.y = ((velocity.x * matrix[1][0]) + (velocity.y * matrix[1][1])) + (velocity.z * matrix[1][2]);
          point.z = ((velocity.x * matrix[2][0]) + (velocity.y * matrix[2][1])) + (velocity.z * matrix[2][2]);
          point.x += origin[9];
          point.y += origin[10] + (*((f32 *) 0x215884));
          point.z += origin[11];
        }
        while (0);
        packet_3 = D_8002C1B0;
        if (packet_3 != 0)
        {
          func_8021E990(point.x, point.y, point.z, size, size, *((f32 *) 0x215888), D_8007B340[0], color[1], color[2], color[3], packet_3);
        }
        ++i_1;
      }
      while (i_1 < state->count);
    }
  }
}

