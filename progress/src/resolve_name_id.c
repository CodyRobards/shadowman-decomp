struct Entry { s32 key; s16 value; s16 pad; };
extern s32 hash_string(void *);
extern void lowercase_string_in_place(void);

s16 resolve_name_id(char *name, struct Entry *table)
{
    s32 key;
    u16 i = 0;

    lowercase_string_in_place();
    if (name[0] == 'd') {
        char ch = name[1];
        if (ch == 'a' && name[2] == 't' && name[3] == ch && name[4] == '\\') {
            name += 5;
        }
    }
    key = hash_string(name);
    while (table[i].value != -1) {
        if (key == table[i].key) {
            return table[i].value;
        }
        i++;
    }
    return -1;
}
