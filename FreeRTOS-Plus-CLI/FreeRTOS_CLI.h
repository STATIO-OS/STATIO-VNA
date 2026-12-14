/*
 * Command shell for the USB serial console.
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio. GPL-3.0, see LICENSE.
 *
 * Same interface the NanoVNA-F command table is written against: each command
 * is a const CLI_Command_Definition_t registered once at start, and its
 * handler gets the argument count and the arguments as strings.
 */
#ifndef COMMAND_INTERPRETER_H
#define COMMAND_INTERPRETER_H

#include "FreeRTOS.h"

#define config_MAX_OUTPUT_SIZE 2000          /* size of the shared output buffer */

/* chp: output buffer; argc: arguments after the command; argv: the arguments */
typedef void (*shellcmd_t)(char *chp, int argc, const char *argv[]);

typedef struct xCOMMAND_LINE_INPUT {
  const char *const pcCommand;               /* the word that runs it, lower case */
  const char *const pcHelpString;            /* one line for "help", ending in "\r\n" */
  shellcmd_t pxCommandInterpreter;           /* handler */
  int8_t cExpectedNumberOfParameters;        /* exact argument count, or -1 for any */
} CLI_Command_Definition_t;

#define xCommandLineInput CLI_Command_Definition_t

/* Add a command. pdPASS, or pdFAIL when the table is full. */
BaseType_t FreeRTOS_CLIRegisterCommand(const CLI_Command_Definition_t *const pxCommandToRegister);

/* Run one input line. The line is split in place. Always returns pdFALSE:
   every command runs once and writes its own output. */
BaseType_t FreeRTOS_CLIProcessCommand(char *pcCommandInput, char *pcWriteBuffer, size_t xWriteBufferLen);

/* The shared output buffer (config_MAX_OUTPUT_SIZE bytes). */
char *FreeRTOS_CLIGetOutputBuffer(void);

/* Word number uxWantedParameter (1 = first after the command) of a line that
   has not been split; its length goes in *pxParameterStringLength. NULL if
   there is no such word. */
const char *FreeRTOS_CLIGetParameter(const char *pcCommandString, UBaseType_t uxWantedParameter,
                                     BaseType_t *pxParameterStringLength);

#endif /* COMMAND_INTERPRETER_H */
