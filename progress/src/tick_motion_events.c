typedef struct { s16 time; s16 sound; void (*fn)(void); s32 pad; } Ent;
typedef struct { s16 count; s16 pad; Ent *ents; } Tbl;
typedef struct { Tbl *tbl; u8 pad[0x34]; } Anim;
typedef struct {
  s16 ids[3]; u8 p0[0xC];
  s16 times[3]; u8 p1[0x18];
  Anim *anims; u8 p2[4];
  s16 next[3];
} Obj;
extern Ent *D_80072BA0;
void play_sound(s32, void *, s32);

/**
 * For each of a node's three motion slots with a running animation, checks the slot's current motion
 * event: when the slot time has reached the event's time, it publishes the event as the current event,
 * plays its sound (if any) at the node's +0x24 position, runs its callback (if any), and advances to
 * the next event.
 */
void tick_motion_events(Obj *obj, u8 *node) {
  s32 slot;

  for (slot = 0; slot < 3; slot++) {
    if (obj->ids[slot] != -1) {
      Tbl *tbl = obj->anims[obj->ids[slot]].tbl;
      if (tbl != 0) {
        Ent *event = &tbl->ents[obj->next[slot]];
        s32 hasEvent = obj->next[slot] < tbl->count;
        s32 elapsedTime = obj->times[slot];
        if (hasEvent && elapsedTime >= event->time) {
          D_80072BA0 = event;
          if (event->sound != -1) {
            play_sound(event->sound, node + 0x24, 0);
          }
          if (event->fn != 0) {
            event->fn();
          }
          obj->next[slot]++;
        }
      }
    }
  }
}

