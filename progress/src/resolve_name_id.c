struct NameIdEntry { s32 hash; s16 id; s16 pad; };
extern s32 hash_string(void *);
extern char *lowercase_string_in_place(char *);

/**
 * Resolves a name (a sound/effect/wave-bank asset name) to its integer id:
 * lowercases the name in place, strips a leading "data\" prefix if present,
 * hashes the rest with hash_string, and linearly searches table for an entry
 * with that hash (entries are {hash, id, pad}, terminated by id == -1).
 * Returns the entry's id, or -1 if the name is not in the table.
 */
s16 resolve_name_id(char *name, struct NameIdEntry *table)
{
    s32 nameHash;
    u16 index = 0;

    lowercase_string_in_place(name);
    if (name[0] == 'd') {
        char secondChar = name[1];
        if (secondChar == 'a' && name[2] == 't' && name[3] == secondChar && name[4] == '\\') {
            name += 5;
        }
    }
    nameHash = hash_string(name);
    while (table[index].id != -1) {
        if (nameHash == table[index].hash) {
            return table[index].id;
        }
        index++;
    }
    return -1;
}
