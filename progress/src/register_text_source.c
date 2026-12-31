extern int gTextSources[];
int text_strcmp(int, int);

/**
 * Looks up tagName in the gTextSources table (0x4B name/value pairs); on a text_strcmp match it stores
 * textBody in that entry's value slot and returns 1, otherwise returns 0 after scanning all entries.
 * Called by register_text_sources_from_asset for each tagged block in an archive entry.
 */
unsigned register_text_source(int tagName, int textBody) {
    unsigned found = 0;
    unsigned index = 0;
    int *entry = gTextSources;
    do {
        if (text_strcmp(tagName, entry[0]) == 0) {
            entry[1] = textBody;
            found = 1;
        }
        index++;
        entry += 2;
    } while (index < 0x4B && found == 0);
    return found;
}

