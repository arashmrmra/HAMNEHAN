#ifndef HAMNEHAN_COMMAND_H
#define HAMNEHAN_COMMAND_H

#define COMMAND_OK       0
#define COMMAND_EXIT   1
#define COMMAND_UNKNOWN -1

typedef struct {
    const char *name;
    int (*execute)(int argc, char **argv);
} HamnehanCommand;

int command_execute(int argc, char **argv);

#endif