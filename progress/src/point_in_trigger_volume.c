typedef struct {
    f32 minX, maxX, minY, maxY, minZ, maxZ;
} TriggerBox;
typedef struct {
    s16 type;
    s16 id;
    TriggerBox box;
} LevelTriggerRecord;
typedef struct {
    char pad00[0xC];
    LevelTriggerRecord *records;
    char pad10[0x12];
    s16 recordCount;
} LevelTriggerHeader;
typedef struct TriggerBoxNode {
    struct TriggerBoxNode *next;
    s32 pad04;
    TriggerBox *box;
} TriggerBoxNode;
s32 point_inside_box(f32, f32, f32, void *);
extern LevelTriggerHeader *gCurrentLevel;
extern f32 gTriggerVolumeBound;
extern TriggerBoxNode *gCollisionBoxListHead;

/**
 * Tests whether the point (x, y, z) is inside a trigger volume. It first
 * scans the current level's trigger records for a water volume (type 2
 * or 6) whose box contains the point, then walks the extra collision-box
 * list (gCollisionBoxListHead: platform bounds, added water boxes). On a
 * hit it publishes the containing box's top surface (maxY) in
 * gTriggerVolumeBound -- callers read the water surface or trigger height
 * from there -- and returns 1; otherwise it returns 0.
 */
s32 point_in_trigger_volume(f32 x, f32 y, f32 z)
{
  LevelTriggerRecord *record;
  s32 index;
  TriggerBoxNode *node;
  TriggerBox *box;
  record = gCurrentLevel->records;
  index = 0;
  if (index < gCurrentLevel->recordCount)
  {
  do
  {
    {
      if (((record->type == 2) || (record->type == 6)) && point_inside_box(x, y, z, &record->box))
      {
 __repair_rows: { gTriggerVolumeBound = record->box.maxY; return 1; }
if (0) goto __repair_rows;
      }
    }
  next_p:
    record++, index++;
  }
  while (index < gCurrentLevel->recordCount);
  }

  node = gCollisionBoxListHead;
  while (node)
  {
    box = node->box;
    if (box && point_inside_box(x, y, z, box))
    {
      gTriggerVolumeBound = box->maxY;
      return 1;
    }
    node = node->next;
  }

  return 0;
}
