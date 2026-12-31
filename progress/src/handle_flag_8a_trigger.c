typedef struct { s32 a; s32 b; void *c; } A;
typedef struct { s32 t; u8 pad[0x10]; u8 f; } B;
typedef struct { u8 pad[0x6C]; B *p; } C;
typedef struct { u8 pad[8]; C *c; } D;
extern struct { u8 pad[0x20]; s32 x; } *gObjectListHeads;
extern D *find_list_node_by_key_and_id(s32, s32, s32);
extern void set_flag(s32);
extern void set_object_spawn_arg(C *, s32);

/**
 * Sets the flag bit trigger->b (bit index into the flag array). For flag
 * 0x8A it looks up the object-list node with key 2 and id 0xF7, and when
 * found sets its object's state fields (type=6, flag byte=1) and records
 * the object's spawn arg, arming that object. Returns the address of
 * trigger->c, an out slot its table-dispatch caller fills in.
 */
void *handle_flag_8a_trigger(A *trigger) {
    D *foundNode;
    C *foundObject;
    B *objectState;
    set_flag(trigger->b);
    if (trigger->b == 0x8A) {
        foundNode = find_list_node_by_key_and_id(gObjectListHeads->x, 2, 0xF7);
        if (foundNode != NULL) {
            foundObject = foundNode->c;
            objectState = foundObject->p;
            objectState->f = 1;
            objectState->t = 6;
            set_object_spawn_arg(foundObject, 1);
        }
    }
    return &trigger->c;
}
