int sound_effect_suppression_active();
int random_next();
void queue_sound(int, int, int);

/**
 * Plays one of two sounds at random for an idle actor: when the actor's
 * state (+0x7A) is 0 and the music/time gate sound_effect_suppression_active passes (returns
 * 0), it queues sound 0x21 if bit 0x100 of the next random value is set,
 * otherwise sound 0x20, both with byte 0x3F and near-max volume 0x7FFF.
 */
void play_random_actor_sound_variant(ActorSoundVariantEntry *entry) {
    if (entry->actor->state == 0 && sound_effect_suppression_active() == 0) {
        if (random_next() & 0x100) {
            queue_sound(0x21, 0x3F, 0x7FFF);
        } else {
            queue_sound(0x20, 0x3F, 0x7FFF);
        }
    }
}
