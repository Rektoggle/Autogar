#ifndef COMMAND_MANAGER_H
#define COMMAND_MANAGER_H

enum Command
{
    CMD_NONE = -1,
    CMD_ALARMA_ON,
    CMD_ALARMA_OFF,
    CMD_PUERTA_ABRIR,
    CMD_PUERTA_CERRAR,
    CMD_LUZ_SALA_ON,
    CMD_LUZ_BANO_ON,
    CMD_PERSIANA_UP,
    CMD_PERSIANA_DOWN,
};

void command_init();
void command_execute(Command cmd);

#endif