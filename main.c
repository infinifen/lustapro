#include "exec.h"
#include "list.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#define MAX_PROG_SIZE 20000

#ifdef NO_STOS
int main() {
    /* printf("rawr"); */
    /* lsp_list_t* l = lsp_list_new(); */
    /* lsp_list_push(l, '3'); */
    /* lsp_list_push(l, '4'); */
    /* lsp_list_push(l, '5'); */
    /* lsp_list_push_back(l, '-'); */
    lsp_list_t* l = lsp_list_unnumberize(-345);
    lsp_list_print(l);
    lsp_list_pop(l);
    lsp_list_print(l);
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
#endif

#ifndef NO_STOS
int main() {
    char* program_buffer = (char*) malloc((MAX_PROG_SIZE + 2) * sizeof(char));
    fgets(program_buffer, MAX_PROG_SIZE, stdin);
    lsp_executor_t exec = lsp_make_executor(program_buffer);
    lsp_execute(&exec);
    free(program_buffer);
}
#endif
