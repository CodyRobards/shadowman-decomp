typedef struct EnvParam EnvParam;
typedef struct EnvFilter EnvFilter;
struct EnvParam
{
  EnvParam *next;
  s32 time;
  s16 type;
  s16 unityPitch;
  union
  {
    s32 value;
    void *pointer;
    struct
    {
      s16 high;
      s16 low;
    } halves;
  } arg;
  union
  {
    s32 duration;
    struct
    {
      s16 volume;
      u8 pan;
      u8 mix;
    } start;
  } payload;
  s32 startDuration;
  s32 wave;
};
struct EnvFilter
{
  EnvFilter *source;
  s32 unk04;
  void (*setParam)(EnvFilter *, s32, s32);
  u8 pad0C[12];
  s16 pan;
  s16 volume;
  s16 left;
  s16 right;
  u16 dry;
  u16 wet;
  u16 leftFrac;
  s16 leftRate;
  s16 leftTarget;
  u16 rightFrac;
  s16 rightRate;
  s16 rightTarget;
  s32 elapsed;
  s32 duration;
  s32 needsUpdate;
  EnvParam *head;
  EnvParam *tail;
};
extern char D_001021E0[];
extern char D_001021E4[];
extern s16 D_800275B0[];
extern void *gSynthDriver;
void audio_assert_noop(char *, char *, s32);
void recycle_synth_node(EnvParam *);
void _free_p_voice(void *, void *);
s32 al_env_mixer_filter(EnvFilter *, s16 *, u16 *, s32, s32, s32);
f32 al_env_scale_by_rate(f32, s32, s32, s32);
s32 func_80111470(EnvFilter *envParam, unsigned int unused, s32 countParam, s32 offset, s32 cmd)
{
  s32 count = countParam;
  EnvFilter *env = envParam;
  s16 first;
  u16 buf;
  s32 lastTime = offset;
  s32 delta;
  s32 v;
  EnvParam *param_1;
  EnvParam *param_2;
  EnvParam *param_3;
  EnvParam *param_4;
  EnvParam *param_5;
  EnvFilter *source;
  EnvFilter *envCopy;
  s16 *volTab;
  s32 one;
  buf = 0;
  first = 0;
  if (env->head != NULL)
  {
    one = 1;
    volTab = D_800275B0;
    do
    {
      s32 oldTime = lastTime;
      lastTime = env->head->time;
      delta = lastTime - oldTime;
      if (count < delta)
      {
        break;
      }
      if (delta < 0)
      {
        audio_assert_noop(D_001021E0, D_001021E4, 0x67);
      }
      if (delta > 160)
      {
        audio_assert_noop(D_001021E0, D_001021E4, 0x68);
      }
      switch (env->head->type)
      {
        case 13:
          param_1 = env->head;
          envCopy = env;
          if (param_1->unityPitch)
        {
          env->setParam(env, 8, 0);
        }
          env->setParam(env, 5, param_1->wave);
          env->setParam(env, 9, 0);
          env->needsUpdate = one;
          env->elapsed = 0;
          env->duration = param_1->startDuration;
          v = param_1->payload.start.volume;
          env->volume = (v * v) >> 15;
          env->pan = param_1->payload.start.pan;
          env->dry = volTab[param_1->payload.start.mix];
          env->wet = volTab[127 - param_1->payload.start.mix];
          if (param_1->startDuration != 0)
        {
          env->left = one;
          env->right = one;
        }
        else
        {
          env->left = (env->volume * volTab[env->pan]) >> 15;
          env->right = (env->volume * volTab[127 - env->pan]) >> 15;
        }
          source = envCopy->source;
          if (source != NULL)
        {
          source->setParam(source, 7, param_1->arg.value);
        }
          break;
        case 11:
        case 12:
        case 16:
          cmd = al_env_mixer_filter(env, &first, &buf, delta, *(volatile s32 *) &offset, cmd);
          if (env->elapsed >= env->duration)
        {
          env->leftTarget = (env->volume * volTab[env->pan]) >> 15;
          env->rightTarget = (env->volume * volTab[127 - env->pan]) >> 15;
          env->left = env->leftTarget;
          env->elapsed = env->duration;
          env->right = env->rightTarget;
        }
        else
        {
          env->left = (s16) al_env_scale_by_rate(env->left, env->elapsed, env->leftRate, env->leftFrac);
          env->right = (s16) al_env_scale_by_rate(env->right, env->elapsed, env->rightRate, env->rightFrac);
        }
          if (env->left == 0)
        {
          env->left = one;
        }
          if (env->right == 0)
        {
          env->right = one;
        }
        {
          EnvParam *panParam = env->head;
          if (panParam->type == 12)
          {
            env->pan = panParam->arg.halves.low;
          }
        }
          if (env->head->type == 11)
        {
          s32 volume;
          EnvParam *volumeParam = *((EnvParam * volatile *) (&env->head));
          env->elapsed = 0;
          volume = volumeParam->arg.value;
          env->volume = (volume * volume) >> 15;
          env->duration = volumeParam->payload.duration;
        }
          if (env->head->type == 16)
        {
          env->dry = volTab[env->head->arg.value];
          env->wet = volTab[127 - env->head->arg.value];
        }
          env->needsUpdate = one;
          break;
        case 14:
          param_2 = env->head;
          if (param_2->unityPitch)
        {
          env->setParam(env, 8, 0);
        }
          env->setParam(env, 5, param_2->arg.value);
          env->setParam(env, 9, 0);
          break;
        case 15:
          do
        {
          cmd = al_env_mixer_filter(env, &first, &buf, delta, offset, cmd);
          env->setParam(env, 4, 0);
        }
        while (0);
          break;
        case 0:
          param_3 = env->head;
          *((s32 *) (((u8 *) param_3->arg.pointer) + 0xD8)) = 0;
          _free_p_voice(gSynthDriver, param_3->arg.pointer);
          break;
        default:
          cmd = al_env_mixer_filter(env, &first, &buf, delta, offset, cmd);
          param_4 = env->head;
          env->setParam(env, param_4->type, param_4->arg.value);
          break;
      }
      count -= delta;
      param_5 = env->head;
      buf += 2 * delta;
      env->head = param_5->next;
      if (env->head == NULL)
      {
        env->tail = NULL;
      }
      recycle_synth_node(param_5);
    }
    while (env->head != NULL);
  }
  cmd = al_env_mixer_filter(env, &first, &buf, count, offset, cmd);
  if (env->elapsed > env->duration)
  {
    env->elapsed = env->duration;
  }
  return cmd;
}
