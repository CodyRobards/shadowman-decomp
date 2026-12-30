/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 update_aim_entry(s32, s32, s32, s32 *, s32, s32, f32); /* extern */
extern s32 gBody;
extern s32 gCameraPos;
extern void *gActor;
extern f32 gAimYawOffsetEntry9;
extern f32 gAimYawOffsetEntry8;
extern f32 gAimYawOffsetEntry7;

/**
 * Releases aim entries 7, 8 and 9 of the current actor's aim state by calling update_aim_entry in mode
 * 0 for each, so their weights ease back to zero and their angles clear. Each entry uses the camera
 * position as target, the body rotation as fallback, the body position as origin and its own yaw
 * offset; the actor update calls this whenever it gives up or finishes an aim/attack sequence.
 */
void release_aim_entries_7_8_9(void) {
    void **actorSlotAddr;
    s32 *bodySlotAddr;
    actorSlotAddr = &gActor;
    bodySlotAddr = &gBody;
    update_aim_entry(7, 0, (*(s32 *)((char *)((*actorSlotAddr)) + 0x10C)), &gCameraPos, (*(&gBody)) + 0x18, (*bodySlotAddr) + 0x24, gAimYawOffsetEntry7);
    update_aim_entry(8, 0, (*(s32 *)((char *)((*actorSlotAddr)) + 0x10C)), &gCameraPos, (*bodySlotAddr) + 0x18, (*bodySlotAddr) + 0x24, gAimYawOffsetEntry8);
    update_aim_entry(9, 0, (*(s32 *)((char *)((*actorSlotAddr)) + 0x10C)), &gCameraPos, (*bodySlotAddr) + 0x18, (*bodySlotAddr) + 0x24, gAimYawOffsetEntry9);
}

