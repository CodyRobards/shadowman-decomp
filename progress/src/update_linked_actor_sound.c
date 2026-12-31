typedef struct { f32 x, y, z; } Vec;
/* Actor/object this update drives: world position at +0x24, its sound-link
 * data at +0x6C, the object-list index (+0x71) whose list it searches for a
 * partner object, and the trigger latch at +0x7A. Something else sets the
 * latch to 1 to start the sound; state 0 copies the latch value into the
 * link's sound mode and clears it. */
typedef struct Obj Obj;
typedef struct { s32 state; s32 mode; s32 handle; Obj *target; } Data;
struct Obj {
    u8 pad0[0x24];
    Vec pos;
    u8 pad30[0x3C];
    Data *data;
    u8 pad70;
    s8 listIndex;
    u8 pad72[8];
    s16 trigger;
};
/* Entry of an object list (gObjectListHeads[listIndex]): a type-2 entry
 * with id 0x151 is a candidate partner object. */
typedef struct Node {
    struct Node *next;
    s32 pad4;
    Obj *obj;
    s32 padC[2];
    s16 id;
    s16 pad16;
    s32 type;
} Node;
typedef struct { u8 pad0[8]; Obj *obj; } Arg;
s32 play_sound(s32, Vec *, s32);
void stop_sound_voice(s32);
f32 distance_sq_between_points(Vec *, Vec *);
extern Node ***gObjectListHeads;

/**
 * Drives one actor's linked sound. State 0 searches the actor's object
 * list for the nearest type-2/id-0x151 object and links to it, remembering
 * the trigger latch as the sound mode. State 1, once triggered, plays the
 * mode's sound at the actor (mode 0: sound 0xDB plus the looping voice
 * 0xE3 whose handle is kept; modes 1/2: the default -1 sound) and moves
 * to state 2. State 2 stops that voice and finishes when the linked
 * object's own state reaches 6.
 */
void update_linked_actor_sound(Arg *arg0) {
    Obj *actor = arg0->obj;
    Data *link = actor->data;
    Obj *found = NULL;
    f32 bestDistSq = 0.0f;

    switch (link->state) {
    case 0: {
        Node *node;
        for (node = *gObjectListHeads[actor->listIndex]; node != NULL; node = node->next) {
            if (node->type == 2 && node->id == 0x151) {
                f32 distSq;
                found = node->obj;
                distSq = distance_sq_between_points(&actor->pos, &found->pos);
                if (link->target == NULL || distSq < bestDistSq) {
                    link->target = found;
                    bestDistSq = distSq;
                }
            }
        }
        if (found != NULL) {
            s32 mode = actor->trigger;
            link->state = 1;
            link->target = found;
            link->mode = mode;
            actor->trigger = 0;
        }
        break;
    }
    case 1:
        if (actor->trigger == 1) {
            switch (link->mode) {
            case 0:
                play_sound(0xDB, &actor->pos, 0);
                link->handle = play_sound(0xE3, &actor->pos, 1);
                link->state = 2;
                break;
            case 1:
                play_sound(-1, &actor->pos, 0);
                link->handle = play_sound(-1, &actor->pos, 1);
                link->state = 2;
                break;
            case 2:
                play_sound(-1, &actor->pos, 0);
                link->handle = play_sound(-1, &actor->pos, 1);
                link->state = 2;
                break;
            }
        }
        break;
    case 2:
        if (link->target->data->state == 6) {
            stop_sound_voice(link->handle);
            link->state = 3;
        }
        break;
    }
}
