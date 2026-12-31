void mark_object_finished(void *arg0);

void request_menu_stack_pop_or_finish(short *arg0) {
    if (arg0[0x34/2] > 0) {
        arg0[0x36/2] |= 0x84;
    } else {
        mark_object_finished(arg0);
    }
}

