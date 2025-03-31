#include "exec.h"
#include "list.h"
#include "stack.h"
#include <stdio.h>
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
    while(lsp_execute_cycle(self)) {}
    lsp_execstack_destroy(&self->stack);
}

void lsp_execstack_clone_nth(lsp_execstack_t* self, size_t nth) {
    lsp_list_t* top_list = lsp_execstack_get(self, nth);
    lsp_execstack_push(self, lsp_list_clone(top_list));
}

void lsp_executor_do_dupnth(lsp_executor_t* self) {
    lsp_list_t* nth = lsp_execstack_pop(&self->stack);
    long long int nth_num;
    lsp_list_numberize(nth, &nth_num);
    lsp_list_destroy(nth);
    lsp_execstack_clone_nth(&self->stack, nth_num);
}

void lsp_executor_do_pushstdin(lsp_executor_t* self) {
    lsp_list_t* top = lsp_execstack_get(&self->stack, 0);
    lsp_list_push(top, getchar());
}

void lsp_executor_do_writechar(lsp_executor_t* self) {
    lsp_list_t* top = lsp_execstack_pop(&self->stack);
    putchar(top->value);
    lsp_list_destroy(top);
}

void lsp_executor_do_negate(lsp_executor_t* self) {
    lsp_list_t* top = lsp_execstack_get(&self->stack, 0);
    lsp_list_t* secondlast = lsp_list_2tail(top);
    if (secondlast) {
        // secondlast->next is guaranteed non-null by 2tail
        if (secondlast->next->value == '-') {
            // technically incurs a immediately returning call to 2tail
            // but it's fine
            lsp_list_pop_back(secondlast);
        } else {
            lsp_list_push_back(secondlast, '-');
        }
    } else {
        // 0 or 1 length list
        top->value = top->value == '-' ?
            0 : '-';
    }
}

void lsp_executor_do_abs(lsp_executor_t* self) {
    lsp_list_t* top = lsp_execstack_get(&self->stack, 0);
    lsp_list_t* secondlast = lsp_list_2tail(top);
    if (secondlast) {
        if (secondlast->next->value == '-') {
            lsp_list_pop_back(secondlast);
        }
    } else {
        // 0 or 1 length
        if (top->value == '-') {
            top->value = 0;
        }
    }
}

void lsp_executor_do_chr(lsp_executor_t* self) {
    lsp_list_t* top = lsp_execstack_pop(&self->stack);
    long long int numeric_value;
    lsp_list_numberize(top, &numeric_value);
    lsp_list_t* char_list = lsp_list_single((char)numeric_value);
    lsp_execstack_push(&self->stack, char_list);
    lsp_list_destroy(top);
}

void lsp_executor_do_ord(lsp_executor_t* self) {
    lsp_list_t* top = lsp_execstack_pop(&self->stack);
    char first_char = top->value;
    lsp_list_destroy(top);
    lsp_execstack_push(&self->stack, lsp_list_unnumberize(first_char));
}

bool lsp_execute_cycle(lsp_executor_t *self) {
    if (self->instruction_pointer > self->program_size) return false;

    char opcode = self->program[self->instruction_pointer];
    #ifdef NO_STOS
    printf("executing opcode %c\n", opcode);
    #endif

    switch (opcode) {
        case '\0':
        case '\n':
            return false;
        case '\'':
            lsp_execstack_push(&self->stack, lsp_list_new());
            break;

        case ',':
            lsp_list_destroy(lsp_execstack_pop(&self->stack));
            break;

        case ';':
            lsp_execstack_exch(&self->stack);
            break;

        case ':':
            lsp_execstack_clone_nth(&self->stack, 0);
            break;

        case '@':
            lsp_executor_do_dupnth(self);
            break;

        case '.':
            lsp_executor_do_pushstdin(self);
            break;

        case '>':
            lsp_executor_do_writechar(self);
            break;

        case '-':
            lsp_executor_do_negate(self);
            break;

        case '^':
            lsp_executor_do_abs(self);
            break;

        case '&':
            lsp_execstack_print(&self->stack);
            break;

        case '[':
            lsp_executor_do_ord(self);
            break;

        case ']':
            lsp_executor_do_chr(self);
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
