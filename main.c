#include "exec.h"
#include "list.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_PROG_SIZE 20000

#ifdef TEST_MAIN
int main() {
    /* printf("rawr"); */
    /* lsp_list_t* l = lsp_list_new(); */
    /* lsp_list_push(l, '3'); */
    /* lsp_list_push(l, '4'); */
    /* lsp_list_push(l, '5'); */
    /* lsp_list_push_back(l, '-'); */
    /* lsp_list_t* l = lsp_list_unnumberize(-345); */
    /* lsp_list_print(l); */
    /* lsp_list_pop(l); */
    /* lsp_list_print(l); */
    /* lsp_list_t* l2 = lsp_list_clone(l); */
    /* long long int a = 0; */
    /* lsp_list_print(l); */
    /* lsp_list_numberize(l, &a); */
    /* printf("numberized %lld\n", a); */
    /* l->next->value = '3'; */
    /* putchar(10); */
    /* lsp_list_print(l2); */
    /* putchar(10); */
    /* lsp_list_destroy(l); */
    /* lsp_list_destroy(l2); */
    /* putchar(10); */

    /* lsp_list_t* x = lsp_list_unnumberize(123); */
    /* lsp_list_t* b = lsp_list_unnumberize(123); */
    /* lsp_list_push_back(x, '0'); */
    /* lsp_list_push_back(x, '-'); */
    /* lsp_list_t* c = lsp_list_unnumberize(-123); */
    /* lsp_list_print(x); */
    /* lsp_list_print(b); */
    /* lsp_list_print(c); */
    /* printf("lt %d\n", lsp_list_num_lessthan(x, b)); */
    /* printf("lt %d\n", lsp_list_num_lessthan(b, x)); */
    /* printf("lt %d\n", lsp_list_num_lessthan(c, x)); */
    long long int a,b;
    scanf("%lld %lld", &a, &b);

    lsp_list_t* al = lsp_list_unnumberize(a);
    lsp_list_t* bl = lsp_list_unnumberize(b);
    lsp_list_print(lsp_list_num_add(al, bl));

    /* lsp_executor_t exec = lsp_make_executor("'rawrnya'roar'topuwu&;&,,&"); */
    /* while (lsp_execute_cycle(&exec)) {} */

}
#endif

#ifndef TEST_MAIN
int main() {
    char* program_buffer = (char*) malloc((MAX_PROG_SIZE + 2) * sizeof(char));
    fgets(program_buffer, MAX_PROG_SIZE, stdin);
    lsp_executor_t exec = lsp_make_executor(program_buffer);
    lsp_execute(&exec);
    free(program_buffer);
    return 0;
}
#endif
