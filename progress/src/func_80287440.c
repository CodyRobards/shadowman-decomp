typedef struct { unsigned char pad0[0x170]; s32 value; s32 field_174; } GlobalStruct;
extern GlobalStruct gObjectTypeTable;
extern void set_current_actor(void);
extern void restore_current_actor(void);
extern void *gActor;
void func_80287440(s32 arg0) {
    set_current_actor();
    gObjectTypeTable.value = arg0;
    gObjectTypeTable.field_174 = *(s32 *)((char *)gActor + 0x10C);
    restore_current_actor();
}
