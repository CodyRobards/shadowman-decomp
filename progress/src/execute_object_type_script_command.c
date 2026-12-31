typedef struct { char pad[0x11]; u8 firstValue; u8 secondValue; u8 thirdValue; } ObjectTypeEntry;
extern ObjectTypeEntry gObjectTypeTable[];

void *execute_object_type_script_command(u8 *scriptCommand) {
    gObjectTypeTable[*(int *)(scriptCommand + 4)].firstValue = scriptCommand[0xB];
    gObjectTypeTable[*(int *)(scriptCommand + 4)].secondValue = scriptCommand[0xF];
    gObjectTypeTable[*(int *)(scriptCommand + 4)].thirdValue = scriptCommand[0x13];
    return scriptCommand + 0x14;
}
