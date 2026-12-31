extern char gSphereQueryRadius[];
void add_model_contacts_near_point(s32, s32, void *);
extern s32 D_8002D320;
extern s32 gPlaneNormalY;
extern s32 gSphereQueryCenter;
extern s32 gContactEntries;
extern s32 gContactEntryCount;

/**
 * Conditionally registers collision contacts for an object: if the object's flags word at +0x7E has
 * bit 0 set and (bit 0x200 clear or D_8002D320 is zero), it calls add_model_contacts_near_point with
 * the query globals at 0x8005EA58 and the word at 0x8005EA54 plus the object, then writes -1 over the
 * first word of the contact entry at gContactEntryCount (the slot after any appended hits). Its first
 * argument is unused.
 */
void maybe_add_model_contacts(int unusedArg0, void *object) {
    u16 objectFlags;
    s32 *contactEntry;

    objectFlags = *(u16 *)((s8 *)object + 0x7E);
    if ((objectFlags & 1) && (!(objectFlags & 0x200) || (D_8002D320 == 0))) {
        add_model_contacts_near_point(gSphereQueryCenter, *(s32 *)((s8 *)&gSphereQueryRadius), object);
        contactEntry = &gContactEntries;
        contactEntry[gContactEntryCount * 3] = -1;
    }
}

