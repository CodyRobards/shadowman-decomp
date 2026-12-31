s32 find_camera_record_in_extruded_triangle(void *, void *, void *);
void add_camera_shake(f32, s32, s32, s32);
typedef struct { u8 pad[0x24]; u8 unk_24; u8 pad2[0x47]; } Ent;
extern Ent gWeaponInfo[];
extern s32 gBody;
extern u8 *gActor;
extern u8 *gCurrentScriptActor;

/**
 * One-shot camera shake for the current script actor: if its +0x66 latch byte is still clear, it asks
 * find_camera_record_in_extruded_triangle whether a camera-motion record position lies inside the extruded triangle formed by
 * the actor's points at +0x164/+0x158/+0x140, and if not, tries the triangle +0x140/+0x14C/+0x164. On
 * a hit (recordIndex >= 0) it calls add_camera_shake with strength 100x the current weapon's byte at
 * +0x24, impact position gBody+0x24, kind 7 and focus recordIndex+0x16, then sets the latch so it
 * fires only once.
 */
void shake_camera_for_current_script_actor(void) {
    s32 recordIndex;
    if (gCurrentScriptActor[0x66] == 0) {
        recordIndex = find_camera_record_in_extruded_triangle(gCurrentScriptActor + 0x164, gCurrentScriptActor + 0x158, gCurrentScriptActor + 0x140);
        if (recordIndex > 0) {
        add_camera_shake((f32)(gWeaponInfo[gActor[0x40]].unk_24 * 0x64), gBody + 0x24, 7, recordIndex + 0x16);
            gCurrentScriptActor[0x66] = 1;
        } else {
            recordIndex = find_camera_record_in_extruded_triangle(gCurrentScriptActor + 0x140, gCurrentScriptActor + 0x14C, gCurrentScriptActor + 0x164);
            if (recordIndex <= 0) return;
        add_camera_shake((f32)(gWeaponInfo[gActor[0x40]].unk_24 * 0x64), gBody + 0x24, 7, recordIndex + 0x16);
            gCurrentScriptActor[0x66] = 1;
        }
    }
}
