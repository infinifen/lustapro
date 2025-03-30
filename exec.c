#include "exec.h"
#include "list.h"
#include "stack.h"
#include <stdlib.h>
#include <string.h>

lsp_executor_t lsp_make_executor(char *program) {
    lsp_executor_t r;
    r.stack = lsp_execstack_create();
    r.program = program;
    r.program_size = strlen(program);
    r.instruction_pointer = 0;
    return r;
}

void lsp_execute(lsp_executor_t *self) {

}

bool lsp_execute_cycle(lsp_executor_t *self) {
    if (self->instruction_pointer > self->program_size) return false;

    char opcode = self->program[self->instruction_pointer];
    printf("executing opcode %c\n", opcode);

    switch (opcode) {
        case '\0':
            return false;
        case '\'':
            lsp_execstack_push(&self->stack, lsp_list_new());
            break;

        case ',':
            lsp_list_destroy(lsp_execstack_pop(&self->stack));
            break;

        case '&':
            lsp_execstack_print(&self->stack);
            break;

        default:
            ;
            lsp_list_t* top = self->stack.top->value;
            lsp_list_push(top, opcode);
            break;
    }

    self->instruction_pointer++;
    return true;
}
