#ifndef LUSTAPRO_EXEC_H
#define LUSTAPRO_EXEC_H

#include <stddef.h>
#include <stdbool.h>
#include "stack.h"

typedef struct lustapro_executor {
    char* program;
    size_t program_size;
    size_t instruction_pointer;
    lsp_execstack_t stack;
} lsp_executor_t;

lsp_executor_t lsp_make_executor(char* program);

void lsp_execute(lsp_executor_t* executor);

bool lsp_execute_cycle(lsp_executor_t* executor);

#endif // LUSTAPRO_EXEC_H
