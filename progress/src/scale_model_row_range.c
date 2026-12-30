extern s32 gCameraMotionJointIndex;
extern void *gCameraAuxBuffer;
extern void *gTransitionMesh;
inline static int inline_fn(int arg0)
{
  return arg0;
}

/**
 * Scales in place, by the given factor, the s16 x/y/z components of the
 * row range of the camera transition mesh selected by
 * gCameraMotionJointIndex. The joint's entry in the aux descriptor table
 * (gCameraAuxBuffer[1], 12 bytes per joint) gives the row count at +4 and
 * the start row at +8; the mesh object's row table at +0x18 is advanced to
 * that start row, then each of the counted rows' three components is
 * multiplied by the factor. The camera model loaders call it (factor 2.0f
 * or a ROM constant) when entry flags bit 0x400 request scaling the
 * selected joint's rows.
 */
void scale_model_row_range(f32 scaleFactor_in)
{
  f32 scale;
  char *rowCursor;
  void *jointEntry;
  s32 rowsDone;
  void **transitionMeshSlot;
  s32 firstRow;
  do
  {
    rowsDone = 0;
    transitionMeshSlot = &gTransitionMesh;
    scale = scaleFactor_in;
    jointEntry = (*((s32 *) (((char *) gCameraAuxBuffer) + 8))) + (gCameraMotionJointIndex * 0xC);
  }
  while (0);
  {
    void *transitionObject;
    u32 startRow;
    char *rowTable;
    u32 startByteOffset;
    transitionObject = *transitionMeshSlot;
    startRow = *((u16 *) (((char *) jointEntry) + 8));
    do
    {
      rowTable = *((char **) (((char *) transitionObject) + 0x18));
    }
    while (0);
    startByteOffset = 3 * (startRow * 2);
    firstRow = (s32) (rowTable + startByteOffset);
    if (((*((u16 *) (((char *) jointEntry) + 4))) == 0) ^ 0)
    {
      return;
    }
    rowCursor = inline_fn(firstRow);
  }
  {
    void *rowNext;
 do { do { rowNext = rowCursor + 4; } while (0); __repair_rows: { *((s16 *) rowCursor) = (s16) ((s32) (((f32) (*((s16 *) rowCursor))) * scale)); rowsDone += 1; rowCursor += 6; *((s16 *) (((char *) rowNext) + (-2))) = (s16) ((s32) (((f32) (*((s16 *) (((char *) rowNext) + (-2))))) * scale)); *((s16 *) (((char *) rowNext) + 0)) = (s16) ((s32) (((f32) (*((s16 *) (((char *) rowNext) + 0)))) * scale)); rowNext += 6; } if (rowsDone < ((s32) (*((u16 *) (((char *) jointEntry) + 4))))) { goto __repair_rows; } } while (0);
  }
}
