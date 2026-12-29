typedef struct { f32 x, y, z, w; } Pt4;
typedef struct { u8 pad00; u8 flags; u8 pad02[6]; u16 index; } EntryInfo;
typedef struct { u8 pad00[0x1C]; Pt4 *f1C; } PtrObj;
typedef struct { u8 pad00[0x34]; f32 m[3][3]; u8 pad58[0x30]; s32 f88; } MatrixObj;
typedef struct { PtrObj *p; MatrixObj *obj; EntryInfo *info; } Slot;
typedef struct { u8 pad00[0x16]; s16 n; u8 pad18[4]; Slot s[5]; u8 pad58[0xB0]; } Group;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0x14]; s32 f14; } Rec30E40;
extern Group gContacts[2];
extern Rec30E40 gMotionAccum;
extern char gCameraMotion[];
extern char gCamera[];
extern PtrObj *gActiveModel;
extern s32 gUnderwater;
s32 func_80108B30(void);
s32 func_80109DB4(s32);
s32 start_motion(void *, void *, s32, s32, s32, s32);
void func_80268E6C(s32, s32);
s32 spawn_effect_actor(f32, void *, s32, s32);
s32 spawn_effect_once(s32, s32);
s32 func_802C9C58(void)
{
  s32 i;
  Pt4 *q;
  EntryInfo *info;
  MatrixObj *obj;
  Vec3 vec;
  f32 *v;
  f32 *m;
  f32 px, py, pz;
  Group *g;

  if (gUnderwater != 0) {
    return 0;
  }
  if (gContacts[0].n != 0) {
    for (i = 0; i < 5; i++) {
      if (gContacts[0].s[i].p == (PtrObj *) -1) {
        break;
      }
      info = gContacts[0].s[i].info;
      if (info == NULL) {
        break;
      }
      gActiveModel = gContacts[0].s[i].p;
      q = &gActiveModel->f1C[info->index];
      if (gContacts[0].s[i].obj != NULL) {
        if (gContacts[0].s[i].obj->f88 == 0) {
          if (q->y < -0.8f) {
            return 0;
          }
        } else {
          gActiveModel = gContacts[0].s[i].p;
          q = &gActiveModel->f1C[info->index];
          if (q != NULL) {
            px = q->x;
            py = q->y;
            pz = q->z;
            m = gContacts[0].s[i].obj->m[0];
            v = &vec.x;
            vec.x = px * m[0] + py * m[1] + pz * m[2];
            v[1] = px * m[3] + py * m[4] + pz * m[5];
            v[2] = px * m[6] + py * m[7] + pz * m[8];
            if (vec.y < -0.8f) {
              return 0;
            }
          }
        }
      }
    }
  }
  if (gContacts[1].n != 0) {
  g = &gContacts[1];
    for (i = 0; i < 5; i++) {
      if (g->s[i].p == (PtrObj *) -1) {
        return 1;
      }
      info = g->s[i].info;
      if (info == NULL) {
        return 1;
      }
      if (info->flags & 0x20) {
        if (gMotionAccum.f14 & 1) {
          spawn_effect_once(1, 9);
          spawn_effect_once(1, 0xD);
          spawn_effect_once(1, 7);
          spawn_effect_once(1, 0xB);
        } else {
          if (func_80108B30() == 0) {
            func_80268E6C(1, -1000);
            func_80109DB4(0);
          }
          spawn_effect_actor(30.0f, gCameraMotion, 9, 0);
          spawn_effect_actor(30.0f, gCameraMotion, 0xD, 0);
          spawn_effect_actor(15.0f, gCameraMotion, 7, 0);
          spawn_effect_actor(15.0f, gCameraMotion, 0xB, 0);
          start_motion(gCamera, gCameraMotion, 0x12, 0xA, 0x28, 2);
          return 1;
        }
      }
    }
    return 1;
  }
  return 1;
}
