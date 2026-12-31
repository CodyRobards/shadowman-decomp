typedef struct {
    s32 unk00;
    u32 command;
    f32 pos[3];
    f32 rot[3];
    u8 unk20[0xc];
    u8 next[1];
} ScriptCommand;

typedef struct {
    u8 pad00[0x10];
    void *script;
    u8 pad14[0x40];
    s32 unk54;
    u8 pad58[0x18];
    s16 unk70;
} ScriptActor;

typedef struct {
    ScriptActor *actor;
    s32 id;
    s32 status;
    s32 unk0c;
} ScriptActorSlot;

extern ScriptActorSlot gActorSlots[];
extern ScriptActor *D_8007B0B8, *gDetachedSlot0Actor;
extern ScriptActor *D_8007C850, *D_8007C854, *D_8007C858;
extern u8 D_002C2B4C[], D_002D46A8[], D_002286E8[];
extern u8 gGameArchive[];
extern u8 *gCurrentView;
extern void *gObjectTypeTable[], *D_80045938, *D_80045A78;
extern u8 *D_80045AB4;
extern void *gScriptQueueState;
extern u8 gDirectionalLightColor[3], gAmbientColor[3];
extern u8 D_8007C2E1, D_8007DB7E, gGameMode, gScriptFadeActive, D_80045C50, gCurrentViewChanged;
extern f32 gScriptFadeValue;
extern s16 D_8004E050;
extern s32 D_8007DC08;

void reload_alt_camera_object(void);
ScriptActor *spawn_particle_with_base_velocity(void *, f32, s32);
void spawn_actors_0x1d_in_slot1_and_7_in_slot0(void);
s32 task_is_active(s32);
void decrement_actor_instance_count(s32);
void retire_and_clear_slot_actors(void);
void force_expire_effect_emitter(ScriptActor *);
void spawn_slot_actor(s32, s32);
void spawn_camera_particles_and_screen_fade(void);
void retire_actor(void *);
void fire_aimed_effect_channel(s32);
void set_current_actor(void *);
void spawn_single_muzzle_effect_at_camera(void);
void spawn_muzzle_effects_at_camera(void);
void restore_current_actor(void);
void spawn_actor(f32 *, f32 *, s32, s32, s32, s32);
void spawn_target_effect_and_screen_fade(void);
void set_slot_actor(s32, s32);
void control_camera_particle_effect(s32);
void control_second_camera_particle_effect(s32);
void start_scrolling_text(s32, s16);
void stop_camera_sweep_sound(void);
void apply_first_saved_weapon_model(void);
void set_state_value(s32, s32);
s32 get_state_value(s32);
void send_audio_sound_request(s32, s16, s32, s32);
void wait_pi_dma_done(void);
void restore_default_camera_pointers(void);
void free_texture_heap_slots_for_owner(void *);
s32 play_sound(s16, s32, s32);

/**
 * Executes one command from an actor's script stream. It switches on the command opcode, performs that
 * command's action (spawning or freeing actors, playing sounds, setting flags, triggering effects) and
 * returns a pointer to the next command in the stream.
 */
void *execute_script_command(ScriptCommand *cmd)
{
    u8 *obj;
    s32 *flags;
    s16 sound;
    void *target;

    switch (cmd->command) {
    case 1:
        reload_alt_camera_object();
        return cmd->next;
    case 0: {
        ScriptActor *actor = spawn_particle_with_base_velocity(cmd->pos, 50.0f, 0);
        D_8007C850 = actor;
        actor->unk70 = -1;
        play_sound(0xaf, (s32)(uintptr_t)cmd->pos, 0);
        return cmd->next;
    }
    case 2:
        spawn_actors_0x1d_in_slot1_and_7_in_slot0();
        return cmd->next;
    case 40:
        if ((u8)task_is_active(0x1d)) {
            decrement_actor_instance_count(0x1d);
        }
        return cmd->next;
    case 3:
        retire_and_clear_slot_actors();
        return cmd->next;
    case 4: {
        ScriptActor *actor = D_8007C850;
        actor->unk54 = 0;
        force_expire_effect_emitter(actor);
        return cmd->next;
    }
    case 5:
        spawn_slot_actor(8, 0);
        return cmd->next;
    case 6: {
        ScriptActor *actor = gActorSlots[0].actor;
        actor->script = NULL;
        gActorSlots[0].actor = NULL;
        gDetachedSlot0Actor = actor;
        gActorSlots[0].status = 0;
        gActorSlots[0].id = -1;
        break;
    }
    case 7: {
        ScriptActor *actor = gDetachedSlot0Actor;
        gDetachedSlot0Actor = NULL;
        D_8007C854 = actor;
        actor->script = D_002C2B4C;
        spawn_camera_particles_and_screen_fade();
        play_sound(-1, (s32)(uintptr_t)gObjectTypeTable[2], 0);
        target = gObjectTypeTable[2];
        sound = 0xbd;
        goto play_sound;
    }
    case 8:
        retire_actor(D_8007C854);
        return cmd->next;
    case 10:
        fire_aimed_effect_channel(1);
        return cmd->next;
    case 12:
        set_current_actor(gObjectTypeTable[0x15c / 4]);
        spawn_single_muzzle_effect_at_camera();
        target = gObjectTypeTable[0x15c / 4];
        sound = 0x37;
        goto play_and_restore;
    case 13:
        set_current_actor(gObjectTypeTable[0x120 / 4]);
        spawn_muzzle_effects_at_camera();
        sound = 0xb9;
        target = gObjectTypeTable[0x120 / 4];
    play_and_restore:
        play_sound(sound, (s32)(uintptr_t)target, 0);
        restore_current_actor();
        return cmd->next;
    case 14:
        spawn_slot_actor(0x1d, 1);
        return cmd->next;
    case 15: {
        ScriptActor *actor = gActorSlots[1].actor;
        D_8007B0B8 = actor;
        actor->script = NULL;
        gActorSlots[1].actor = NULL;
        gActorSlots[1].status = 0;
        gActorSlots[1].id = -1;
        break;
    }
    case 16: {
        ScriptActor *actor = D_8007B0B8;
        D_8007B0B8 = NULL;
        D_8007C858 = actor;
        actor->script = D_002D46A8;
        break;
    }
    case 17:
        retire_actor(D_8007C858);
        return cmd->next;
    case 18:
        spawn_actor(cmd->pos, cmd->rot, 0x21, 0, 0, 0);
        return cmd->next;
    case 19:
        gDirectionalLightColor[0] = 0xb9;
        gDirectionalLightColor[1] = 0x92;
        gDirectionalLightColor[2] = 0x48;
        gAmbientColor[0] = 0x3c;
        gAmbientColor[1] = 0x1b;
        gAmbientColor[2] = 0;
        break;
    case 20:
        gDirectionalLightColor[0] = 0x2c;
        gDirectionalLightColor[1] = 0x4a;
        gDirectionalLightColor[2] = 0x69;
        gAmbientColor[0] = 0;
        gAmbientColor[1] = 0xf;
        gAmbientColor[2] = 0x11;
        break;
    case 21:
        D_8007C2E1 = 1;
        break;
    case 22:
        D_8007C2E1 = 0;
        break;
    case 23:
        spawn_target_effect_and_screen_fade();
        return cmd->next;
    case 9: case 24:
        set_slot_actor(7, 1);
        return cmd->next;
    case 25:
        control_camera_particle_effect(0);
        play_sound(0xb5, (s32)(uintptr_t)D_80045938, 1);
        return cmd->next;
    case 26:
        control_camera_particle_effect(1);
        sound = 0xbb;
        target = D_80045938;
    play_sound:
        play_sound(sound, (s32)(uintptr_t)target, 0);
        return cmd->next;
    case 27:
        control_camera_particle_effect(2);
        return cmd->next;
    case 28:
        control_second_camera_particle_effect(0);
        return cmd->next;
    case 29:
        control_second_camera_particle_effect(1);
        return cmd->next;
    case 30:
        control_second_camera_particle_effect(2);
        return cmd->next;
    case 31:
        start_scrolling_text((s32)(uintptr_t)gGameArchive, 0x57);
        D_80045C50 = 0;
        D_8007DB7E = 1;
        break;
    case 32:
        if ((u8)task_is_active(0x10)) {
            decrement_actor_instance_count(0x10);
        }
        if ((u8)task_is_active(0x11)) {
            decrement_actor_instance_count(0x11);
        }
        if ((u8)task_is_active(0x1c)) {
            decrement_actor_instance_count(0x1c);
        }
        return cmd->next;
    case 33:
        stop_camera_sweep_sound();
        return cmd->next;
    case 34:
        set_current_actor(D_80045A78);
        apply_first_saved_weapon_model();
        restore_current_actor();
        return cmd->next;
    case 35:
        if (gGameMode == 4) {
            set_state_value(3, 9000);
        }
        return cmd->next;
    case 36:
        set_state_value(3, 0);
        return cmd->next;
    case 37:
        gScriptFadeActive = 1;
        gScriptFadeValue = get_state_value(3) * *(f32 *)0x21ac94;
        break;
    case 41:
        send_audio_sound_request(0x28, -1, 1, 0x7f);
        wait_pi_dma_done();
        restore_default_camera_pointers();
        if (gScriptQueueState != NULL) {
            free_texture_heap_slots_for_owner(gScriptQueueState);
            gScriptQueueState = NULL;
        }
        D_8007DC08 = 2;
        gCurrentViewChanged = 1;
        gCurrentView = D_002286E8;
        break;
    case 42:
        retire_actor(*(void **)((u8 *)gObjectTypeTable[0x6c / 4] + 0x88));
        gObjectTypeTable[0x6c / 4] = NULL;
        break;
    case 45:
        D_8004E050 = (s32)cmd->pos[0] + 1;
        break;
    case 46:
        obj = D_80045AB4;
        if (obj == NULL || *(s32 *)(*(u8 **)(obj + 0x88) + 0x18) != 1) {
            return cmd->next;
        }
        flags = (s32 *)(*(u8 **)(obj + 0x6c) + 0x44);
        if (*flags & 0x10) {
            *flags ^= 0x10;
        }
        break;
    }
    return cmd->next;
}
