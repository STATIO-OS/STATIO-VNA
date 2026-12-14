/*
 * Command shell for the USB serial console.
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio. GPL-3.0, see LICENSE.
 *
 * A fixed table of registered commands, a splitter that turns the input line
 * into argc/argv, and the built-in "help". Messages and help layout follow
 * what NanoVNA-F prints, so host tools see the same console.
 */
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "system.h"
#include "FreeRTOS_CLI.h"

#define CLI_MAX_COMMANDS 64
#define CLI_MAX_ARGS     16

static void cmd_help(char *chp, int argc, const char *argv[]);
static const CLI_Command_Definition_t help_def = {
  "help", "lists all the registered commands\r\n", cmd_help, 0
};

static const CLI_Command_Definition_t *table[CLI_MAX_COMMANDS] = { &help_def };
static int table_n = 1;
static char out_buf[config_MAX_OUTPUT_SIZE];

BaseType_t FreeRTOS_CLIRegisterCommand(const CLI_Command_Definition_t *const cmd)
{
  BaseType_t ok = pdFAIL;
  configASSERT(cmd);
  taskENTER_CRITICAL();
  if (cmd != NULL && table_n < CLI_MAX_COMMANDS) { table[table_n++] = cmd; ok = pdPASS; }
  taskEXIT_CRITICAL();
  return ok;
}

/* Split line in place on spaces: words[0] is the command. Returns the word count. */
static int split(char *line, const char *words[], int max)
{
  int n = 0;
  char *p = line;
  while (*p) {
    while (*p == ' ') *p++ = 0;
    if (!*p) break;
    if (n < max) words[n++] = p;
    while (*p && *p != ' ') p++;
  }
  return n;
}

BaseType_t FreeRTOS_CLIProcessCommand(char *pcCommandInput, char *pcWriteBuffer, size_t xWriteBufferLen)
{
  const char *words[CLI_MAX_ARGS + 1];
  int n, i;
  (void)xWriteBufferLen;

  n = split(pcCommandInput, words, CLI_MAX_ARGS + 1);
  if (n == 0) return pdFALSE;

  for (i = 0; i < table_n; i++) {
    const CLI_Command_Definition_t *c = table[i];
    if (strcmp(words[0], c->pcCommand) != 0) continue;
    if (c->cExpectedNumberOfParameters >= 0 && n - 1 != c->cExpectedNumberOfParameters) {
      dbprintf("Incorrect command parameter(s).\r\n");
      return pdFALSE;
    }
    c->pxCommandInterpreter(pcWriteBuffer, n - 1, &words[1]);
    return pdFALSE;
  }
  dbprintf("Command not recognised.\r\n");
  return pdFALSE;
}

char *FreeRTOS_CLIGetOutputBuffer(void)
{
  return out_buf;
}

const char *FreeRTOS_CLIGetParameter(const char *s, UBaseType_t want, BaseType_t *len)
{
  UBaseType_t word = 0;
  *len = 0;
  if (want == 0) return NULL;
  while (*s) {
    while (*s == ' ') s++;
    if (!*s) break;
    if (word == want) {
      const char *start = s;
      while (*s && *s != ' ') { s++; (*len)++; }
      return start;
    }
    while (*s && *s != ' ') s++;
    word++;
  }
  return NULL;
}

static void cmd_help(char *chp, int argc, const char *argv[])
{
  int i, pad;
  (void)chp; (void)argc; (void)argv;
  dbprintf("There are all commands\r\n");
  for (i = 0; i < table_n; i++) {
    dbprintf("%s:", table[i]->pcCommand);
    for (pad = 20 - (int)strlen(table[i]->pcCommand); pad > 0; pad--) dbprintf(" ");
    dbprintf("%s", table[i]->pcHelpString);
  }
}
