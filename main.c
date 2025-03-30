#include "exec.h"
#include "list.h"
#include <stdio.h>

int main() {
    /* printf("rawr"); */
    lsp_list_t* l = lsp_list_new();
    lsp_list_push(l, '-');
    lsp_list_push(l, '3');
    lsp_list_push(l, '4');
    lsp_list_push(l, '5');
    lsp_list_t* l2 = lsp_list_clone(l);
    long long int a = 0;
    lsp_list_print(l);
    lsp_list_numberize(l, &a);
    printf("numberized %lld\n", a);
    l->next->value = '3';
    putchar(10);
    lsp_list_print(l2);
    putchar(10);
    lsp_list_destroy(l);
    lsp_list_destroy(l2);
    putchar(10);

    lsp_executor_t exec = lsp_make_executor("'rawrnya'roar'topuwu&;&,,&");
    while (lsp_execute_cycle(&exec)) {}

}
