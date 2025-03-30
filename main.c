#include "exec.h"
#include "list.h"
#include <stdio.h>

int main() {
    /* printf("rawr"); */
    /* lsp_list_t* l = lsp_list_new(); */
    /* lsp_list_push(l, 'a'); */
    /* lsp_list_push(l, 'b'); */
    /* lsp_list_push(l, 'c'); */
    /* lsp_list_t* l2 = lsp_list_clone(l); */
    /* l->next->value = '3'; */
    /* lsp_list_print(l); */
    /* lsp_list_print(l2); */
    /* lsp_list_destroy(l); */
    /* lsp_list_destroy(l2); */
    /* putchar(10); */

    lsp_executor_t exec = lsp_make_executor("'rawrnya'roar&,,&");
    while (lsp_execute_cycle(&exec)) {}

}
