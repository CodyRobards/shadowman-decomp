/* Actor entry handed to the sequence advancers: the actor node at +8
 * (the same +8 slot advance_actor_sequence_on_contact reads flags from). */
typedef struct ActorSequenceEntry ActorSequenceEntry;
typedef struct ActorSequenceNode ActorSequenceNode;
typedef struct ActorSequenceState ActorSequenceState;
typedef struct ActorSequenceTable ActorSequenceTable;

struct ActorSequenceTable {
    u8 pad00[8];
    s32 count;
};

struct ActorSequenceState {
    s32 index;
    u8 pad04[0xC];
    ActorSequenceTable *table;
};

struct ActorSequenceNode {
    u8 pad00[0x68];
    ActorSequenceState *sequenceState;
};

struct ActorSequenceEntry {
    u8 pad00[8];
    ActorSequenceNode *actor;
};

/**
 * Advances the actor's sound/sequence state by one step: the index at
 * +0x00 of the state (reached via the entry's actor at +0x68) is
 * incremented, and if it reaches the count at +8 of the state's table
 * (+0x10) it is clamped back to the last entry (count - 1).
 */
void advance_actor_sequence(ActorSequenceEntry *entry) {
    ActorSequenceState *sequence;
    s32 newIndex;

    sequence = entry->actor->sequenceState;
    newIndex = sequence->index + 1;
    sequence->index = newIndex;
    if (newIndex >= sequence->table->count) {
        sequence->index = sequence->table->count - 1;
    }
}
