/* Collision sweep segment (see sweep_segment_against_object and the sibling prepare_sweep_for_tri_test):
 * start/end are the segment endpoints, radius its thickness, direction end-start.
 * dist at +0x7C is the word the sweep tests stamp with their hit distance. */
typedef struct {
    f32 start[3];
    f32 end[3];
    f32 radius;
    f32 direction[3];
    u8 pad28[0x34];
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    u8 pad68[0x14];
    f32 dist;
} SweepCollState;

/* Object transform used by the sweep test: a 3x4 matrix at +0x34 whose first
 * three rows are the rotation and whose fourth row is the translation. */
typedef struct {
    u8 pad0[0x34];
    f32 matrix[4][3];
} SweepObject;

int transform_segment_to_object_space(SweepCollState *src, SweepObject *obj, SweepCollState *out)
{
  f32 delta[3];
  f32 *matrix = obj->matrix[0];
  delta[0] = src->start[0] - obj->matrix[3][0];
  delta[1] = src->start[1] - obj->matrix[3][1];
  delta[2] = src->start[2] - obj->matrix[3][2];
  out->start[0] = ((delta[0] * matrix[0]) + (delta[1] * matrix[3])) + (delta[2] * matrix[6]);
  out->start[1] = ((delta[0] * matrix[1]) + (delta[1] * matrix[4])) + (delta[2] * matrix[7]);
  out->start[2] = ((delta[0] * matrix[2]) + (delta[1] * matrix[5])) + (delta[2] * matrix[8]);
  delta[0] = src->end[0] - obj->matrix[3][0];
  delta[1] = src->end[1] - obj->matrix[3][1];
  delta[2] = src->end[2] - obj->matrix[3][2];
  out->end[0] = ((delta[0] * matrix[0]) + (delta[1] * matrix[3])) + (delta[2] * matrix[6]);
  out->end[1] = ((delta[0] * matrix[1]) + (delta[1] * matrix[4])) + (delta[2] * matrix[7]);
  out->end[2] = ((delta[0] * matrix[2]) + (delta[1] * matrix[5])) + (delta[2] * matrix[8]);
  out->radius = src->radius;
  out->direction[0] = out->end[0] - out->start[0];
  out->direction[1] = out->end[1] - out->start[1];
  out->direction[2] = out->end[2] - out->start[2];
  out->unk5C = src->unk5C;
  out->unk60 = src->unk60;
  out->unk64 = src->dist;
}
