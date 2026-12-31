typedef struct { u8 state; u8 flag5pad; s16 id; u8 b4; u8 b5; s16 h6; s16 h8; s16 hA; char box[1]; } S;
typedef struct { char pad[8]; S *p; } Obj;
typedef struct { f32 x, y, z; } P;
typedef struct { char pad0[6]; u8 unk6; char pad7[0x85]; u8 unk8C; } G;
s32 point_inside_box(f32, f32, f32, void *);
s32 is_music_playing_or_queued(void);
void send_audio_sound_request(s32, s32, s32, s32);
void unlink_and_free_list_node(void *);
extern s32 gUpdateFlags, D_800458F0, gLevelId;
extern G gEffectState;
extern volatile s16 D_8004DF18;
extern s16 D_8004DF40;
extern P *gView;

/**
 * If updates are enabled and the view position is inside this sound-trigger zone's box, plays the
 * zone's sound: state 1 just marks it fired (state 2); otherwise a level-dependent jump table (kept
 * for matching) either records the sound id, plays it unless music is already playing one of
 * {1,0x33,0x45}, or plays it with a scaled first parameter. Afterwards, if the zone's b5 flag is set,
 * the node is unlinked via unlink_and_free_list_node.
 */
void update_sound_trigger(Obj *node) {
    S *zone = node->p;

    if ((gUpdateFlags & 1) && D_800458F0 == 0 && gEffectState.unk6 != 1 && gEffectState.unk8C != 5 &&
        zone != 0 && zone->state != 2 && zone->id != D_8004DF18 &&
        point_inside_box(gView->x, gView->y, gView->z, zone->box)) {
        if (zone->state == 1) {
            zone->state = 2;
            return;
        }
        {
            static void *const keepjt[3] = { &&La, &&Lb, &&Ldef };
            s32 swv = gLevelId;
            if ((u32)swv < 0x13) {
                goto *(void *)jtbl_1006A0[swv];
            }
            send_audio_sound_request((s32)((f32)zone->h8 * *(f32 *)0x1006EC), zone->id, zone->b4, zone->h6);
            goto Lend;
        }
La:
        D_8004DF40 = zone->id;
        goto Lend;
Lb:
        if (is_music_playing_or_queued() && (D_8004DF18 == 1 || D_8004DF18 == 0x33 || D_8004DF18 == 0x45)) {
            goto Lend;
        }
Ldef:
        send_audio_sound_request((s32)((f32)zone->h8 * *(f32 *)0x1006EC), zone->id, zone->b4, zone->h6);
Lend:
        if (zone->b5) {
            unlink_and_free_list_node(node);
        }
    }
}

