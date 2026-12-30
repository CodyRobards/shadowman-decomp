typedef struct 
{
  char pad[0xC];
  char *list;
  char pad2[0x12];
  s16 count;
} Hdr;
typedef struct 
{
  s16 kind;
  s16 id;
  f32 x1;
  f32 y1;
  f32 z1;
  f32 x2;
  f32 y2;
  f32 z2;
} Rec;
typedef struct Node
{
  struct Node *next;
  s32 pad;
  void *record;
} Node;
s32 point_inside_box(f32, f32, f32, void *);
extern Hdr *gCurrentLevel;
extern f32 gTriggerVolumeBound;
extern Node *D_8002E0A4;
s32 point_in_trigger_volume(f32 arg0, f32 arg1, f32 arg2)
{
  char *p;
  s32 i;
  Node *n;
  Rec *r;
  p = gCurrentLevel->list;
  i = 0;
  if (i < gCurrentLevel->count)
  {
  do
  {
    {
      if ((((*((s16 *) p)) == 2) || ((*((s16 *) p)) == 6)) && point_inside_box(arg0, arg1, arg2, p + 4))
      {
 __repair_rows: { gTriggerVolumeBound = *((f32 *) (p + 0x10)); return 1; }
if (0) goto __repair_rows;
      }
    }
  next_p:
    p += 0x1C, i++;
  }
  while (i < gCurrentLevel->count);
  }

  n = D_8002E0A4;
  while (n)
  {
    r = n->record;
    if (r && point_inside_box(arg0, arg1, arg2, r))
    {
      gTriggerVolumeBound = *((f32 *) (((char *) r) + 0xC));
      return 1;
    }
    n = n->next;
  }

  return 0;
}

