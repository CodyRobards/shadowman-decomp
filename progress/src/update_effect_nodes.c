typedef struct Rec {
    s32 f00;
    s32 pad04;
    s32 f08;
    s32 f0C;
    u32 f10;
    u32 f14;
    u8 pad18[8];
    void *f20;
    void *f24;
    struct Rec *f28;
} Rec;

extern Rec *gEffectNodeList;
extern void *jtbl_217CB0[];
extern void *jtbl_217CE0[];
void update_effect_node_motion_or_sound(Rec *, s32, s32);
void spawn_timed_effects_at_model_points(Rec *, s32, s32);
void allocate_ring_effect_data(Rec *);
void allocate_particle_effect_data(Rec *);
void allocate_effect_timer(Rec *);
void update_spinning_ring_particle_effect(Rec *, s32, s32);
void spawn_effect_particles(Rec *, s32, s32);
void burst_random_effects_at_position(Rec *, s32, s32);
void spawn_effect_at_each_model_point(Rec *, s32, s32);
void free_sound_node(Rec *, s32);
void update_timed_debris_burst_effect(Rec *, s32, s32);
void burst_six_particles_and_free_node(Rec *, s32, s32);
void effect_update_nodes_end_noop(void);

/**
 * Walks the effect node list each frame: runs the type/flag-gated sound-effect updates,
 * then dispatches by node type through the two jump tables to spawn, update, or free each
 * node's effect (lazily allocating its private data), and finally calls the empty
 * end-of-list stub.
 */
void update_effect_nodes(void) {
    static void *cases[] = {
        &&a_1, &&a_2, &&a_3, &&a_4, &&a_end,
        &&b_1, &&b_2, &&b_3, &&b_def, &&b_4, &&b_end
    };
    Rec *node;
    Rec *nextNode;
    u32 tableIndex;
    s32 enabledValue;
    void **firstJumpTable;
    void **secondJumpTable;

    node = gEffectNodeList;
    if (node != NULL) {
        enabledValue = 1;
        firstJumpTable = jtbl_217CB0;
        secondJumpTable = jtbl_217CE0;
        do {
            nextNode = node->f28;
            if (*((u8 *)node + 0x17) == enabledValue) {
                if (node->f10 == 0) {
                    update_effect_node_motion_or_sound(node, node->f00, node->f08);
                } else if (node->f10 < 4) {
                    spawn_timed_effects_at_model_points(node, node->f00, node->f08);
                }
            }
            if ((node->f14 & 0xFFFF0000) == 0x1000000) {
                tableIndex = node->f0C - 1;
                if (tableIndex >= 11) {
                    goto a_end;
                }
                goto *firstJumpTable[tableIndex];
            a_1:
                if (node->f20 == NULL) allocate_ring_effect_data(node);
                update_spinning_ring_particle_effect(node, node->f00, node->f08);
                goto a_end;
            a_2:
                if (node->f20 == NULL) allocate_particle_effect_data(node);
                spawn_effect_particles(node, node->f00, node->f08);
                *((u8 *)node + 0x16) = enabledValue;
                goto a_end;
            a_3:
                if (node->f20 == NULL) allocate_effect_timer(node);
                goto a_end;
            a_4:
                burst_random_effects_at_position(node, node->f00, node->f08);
            a_end:
                ;
            }
            if (*((u8 *)node + 0x15) == enabledValue) {
                tableIndex = node->f0C - 1;
                if (tableIndex >= 11) {
                    goto b_def;
                }
                goto *secondJumpTable[tableIndex];
            b_1:
                spawn_effect_at_each_model_point(node, node->f00, node->f08);
                free_sound_node(node, 0);
                goto b_end;
            b_2:
                update_spinning_ring_particle_effect(node, node->f00, node->f08);
                goto b_end;
            b_3:
                if (node->f20 == NULL) allocate_effect_timer(node);
                update_timed_debris_burst_effect(node, node->f00, node->f08);
                goto b_end;
            b_def:
                free_sound_node(node, 0);
                goto b_end;
            b_4:
                burst_six_particles_and_free_node(node, node->f00, node->f08);
            b_end:
                ;
            }
            node = nextNode;
        } while (node != NULL);
    }
    effect_update_nodes_end_noop();
}
