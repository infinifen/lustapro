#ifndef LUSTAPRO_STACK_H
#define LUSTAPRO_STACK_H

#include "list.h"
#include <stddef.h>
struct lustapro_execstack_node {
    lsp_list_t* value;
    struct lustapro_execstack_node* next;
};

typedef struct lustapro_execstack {
    struct lustapro_execstack_node* top;
    size_t height;
} lsp_execstack_t;

lsp_execstack_t lsp_execstack_create();

void lsp_execstack_push(lsp_execstack_t* self, lsp_list_t* list);
lsp_list_t* lsp_execstack_pop(lsp_execstack_t* self);
lsp_list_t* lsp_execstack_get(lsp_execstack_t* self, size_t idx);
void lsp_execstack_exch(lsp_execstack_t* self);

void lsp_execstack_print(lsp_execstack_t* self);

void lsp_execstack_destroy(lsp_execstack_t* self);
#endif // LUSTAPRO_STACK_H
