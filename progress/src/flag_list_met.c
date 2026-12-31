int flag_is_set(int);
/**
 * Tests a zero-terminated flag list: a positive entry is a flag id that must be set, and a negated
 * entry (~flagId) is a flag that must not be set. Returns 1 if every requirement is met (including an
 * empty list), otherwise 0.
 */
int flag_list_met(int *flagList) {
    int *entry;
    if (*flagList == 0) goto decomp_shared_return;
    entry = flagList;
    do {
        int entryValue = *entry;
        if (entryValue > 0) {
            if (flag_is_set(entryValue) == 0) return 0;
        } else {
            if (flag_is_set(~entryValue) != 0) return 0;
        }
        entry++;
    } while (*entry != 0);
    decomp_shared_return:
return 1;
}

