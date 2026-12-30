typedef struct { s16 x, y, z; u16 r; } Obj4F44;
typedef struct { f32 x, y, z, r; } Sph4F44;
typedef struct { u8 pad0; u8 flags; u8 pad2[6]; u16 plane; Obj4F44 s; } Face4F44;
typedef struct { f32 a, b, c, d; } Plane4F44;
typedef struct { u8 pad[0x14]; Face4F44 *faces; u8 pad18[4]; Plane4F44 *planes; } Model4F44;
typedef struct { Model4F44 *model; void *obj; Face4F44 *face; } Hit4F44;
extern void *gActiveObject;
extern Hit4F44 gContactEntries[];
extern s32 gContactEntryCount;
extern Model4F44 *gActiveModel;
//INL
/**
 * Tests a query sphere against a range of faces of the active collision model and appends a contact
 * entry for every face whose plane and bounding sphere the sphere touches (skipping flag-bit-0 faces,
 * capped at 1000 contacts). Called per object by traverse_bsp_for_sphere_contacts during collision contact collection.
 */
void collect_sphere_face_contacts(Obj4F44 *obj, Sph4F44 *s, s32 first, s32 num)
{
  f32 radius = s->r, dist;
  f32 k = radius * radius * (*((f32 *) 0x2023A4));
  f32 rr = (f32)obj->r * (f32)obj->r;
  f32 x = s->x, y, z;
  f32 dx = obj->x - x, dy, dz;
  y = s->y;
  dy = obj->y - y;
  z = s->z;
  dz = obj->z - z;
  dist = dx * dx + dy * dy + dz * dz;
  if (dist < rr + k)
  {
    f32 rad = radius;
    s32 count = gContactEntryCount;
    Hit4F44 *hit = &gContactEntries[count];
    
    Face4F44 *face = gActiveModel->faces + first;
    Plane4F44 *planes = gActiveModel->planes;
    while (--num != -1)
    {
      if (!(face->flags & 1))
      {
        Plane4F44 *p = &planes[face->plane];
        if (/*T*/(dist = p->a * x + p->b * y + p->c * z + p->d, __builtin_fabsf(dist)) < rad)
        {
          f32 fr = (f32)face->s.r * (f32)face->s.r;
          f32 ex = x - face->s.x;
          f32 ey = y - face->s.y;
          f32 ez = z - face->s.z;
          if (ex * ex + ey * ey + ez * ez < fr + k)
          {
            if (count >= 1000) break;
            hit->model = gActiveModel;
            hit->face = face;
            hit->obj = gActiveObject;
            hit++;
            count++;
          }
        }
      }
      face++;
    }
    gContactEntryCount = count;
  }
}
