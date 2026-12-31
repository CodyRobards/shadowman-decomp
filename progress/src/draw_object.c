s8 *set_mem(s8 *, s8, s32);
void project_and_draw_model(void *, s32);
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
s32 multiply_3x4_matrices(s32, void *, s32);
s32 multiply_matrix(void *, s32 *, void *);
s32 angles_to_matrix(void *, void *);
s32 build_euler_rotation_matrix(void *, s32 *);
void apply_model_alpha(s32, u8);
void apply_model_color(s32);
extern s32 gLoadedObject;
extern s32 gView;
/**
 * Draws an object if it has a model (+0x64) and model list (+0x80): builds its rotation matrix from
 * the angles at +0x18 (multiplying when flags&2, directly otherwise), copies the position at +0x24
 * into the matrix translation, scales the matrix rows by the scale at +0x30, selects the model
 * (advanced by modelIndex*0x10 when positive), pushes the view matrix, multiplies it by the object
 * matrix, projects/draws the model, and pops the matrix.
 */
void draw_object(void *object, s32 flags, s32 arg2, s32 modelIndex)
{
  s32 rotationMatrix[4];
  s32 scratch[8];
  s32 sp40[12];
  s32 selectedModel;
  void *angles;
  void *viewMatrix;
  void *objectMatrix;
  f32 scale;
  set_mem(&sp40, 0, 0x30);
  if (((*((s32 *) (((char *) object) + 0x64))) != 0) && ((*((s32 *) (((char *) object) + 0x80))) != 0))
  {
    angles = object + 0x18;
    if (flags & 2)
    {
      build_euler_rotation_matrix(angles, &rotationMatrix);
      ;
      multiply_matrix(object + 0x34, &rotationMatrix, object + 0x34);
    }
    else
    {
      angles_to_matrix(angles, object + 0x34);
    }
    objectMatrix = object + 0x34;
    *((f32 *) (((char *) objectMatrix) + 0x24)) = *((f32 *) (((char *) object) + 0x24));
    *((f32 *) (((char *) objectMatrix) + 0x28)) = *((f32 *) (((char *) object) + 0x28));
    *((f32 *) (((char *) objectMatrix) + 0x2C)) = *((f32 *) (((char *) object) + 0x2C));
    scale = *((f32 *) (((char *) object) + 0x30));
    *((f32 *) (((char *) object) + 0x34)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0x4)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0x8)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0xC)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0x10)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0x14)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0x18)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0x1C)) *= scale;
    *((f32 *) (((char *) objectMatrix) + 0x20)) *= scale;
    apply_model_alpha(*((s32 *) (((char *) object) + 0x64)), *((u8 *) (((char *) object) + 0x70)));
    if (flags & 4)
    {
      apply_model_color(*((s32 *) (((char *) object) + 0x64)));
    }
    if (modelIndex > 0)
    {
      selectedModel = (*((s32 *) (((char *) object) + 0x80))) + (modelIndex * 0x10);
      *((s32 *) (((char *) object) + 0x80)) = selectedModel;
      gLoadedObject = selectedModel;
    }
    else
    {
      gLoadedObject = *((s32 *) (((char *) object) + 0x80));
    }
    push_view_matrix((f32 *) (gView + 0x3C));
    viewMatrix = (void *) (gView + 0x3C);
    multiply_3x4_matrices(gView + 0x3C, objectMatrix, gView + 0x3C);
    project_and_draw_model(object, 1);
    pop_view_matrix((f32 *) (gView + 0x3C));
  }
}


