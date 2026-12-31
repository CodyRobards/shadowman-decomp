typedef struct { char pad[0x64]; s32 f64; char pad2[0x18]; s32 f80; char pad3[4]; s32 f88; } Obj;
typedef struct { char pad[8]; Obj *p8; char pad2[8]; } R;
s32 mem_block_free(s32);
s32 retire_actor(s32);
extern R gObjectTypeTable[];

/**
 * Handles one entry whose object type is at +4: for types 3, 5, 0xF, 0x13, 0x12 and 0xD with a
 * registered gObjectTypeTable object, it frees that object's blocks at +0x64/+0x80 when the type is 5,
 * retires the actor at +0x88, and clears the table slot. Always returns entry+8, the next entry.
 */
void *cleanup_actor_object_type_entry(char *entry) {
    s32 objectType = *(s32 *)(entry + 4);
    if (objectType == 3 || objectType == 5 || objectType == 0xF || objectType == 0x13 || objectType == 0x12 || objectType == 0xD) {
        R *typeTable = gObjectTypeTable;
        R *typeEntry = &typeTable[objectType];
        if (typeEntry->p8 != 0) {
            typeTable += 5;
            if (objectType == 5) {
                mem_block_free(typeTable->p8->f64);
                mem_block_free(typeTable->p8->f80);
                typeTable->p8->f64 = 0;
                typeTable->p8->f80 = 0;
            }
            retire_actor(typeEntry->p8->f88);
            typeEntry->p8 = 0;
        }
    }
    return entry + 8;
}

