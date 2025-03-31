#include "list.h"


#include <ctype.h>
#include <limits.h>
#include <stdlib.h>

lsp_list_t* lsp_list_new() {
    lsp_list_t* new_list = (lsp_list_t*) malloc(sizeof(lsp_list_t));
    new_list->value = 0;
    new_list->next = NULL;
    return new_list;
}

// Allocate a new single-element list and return it.
lsp_list_t* lsp_list_single(char el) {
    lsp_list_t* l = lsp_list_new();
    l->value = el;
    return l;
}

void lsp_list_clone_inner(lsp_list_t* from, lsp_list_t* to) {
    to->value = from->value;
    if (from->next) {
        lsp_list_t* new_node = lsp_list_new();
        to->next = new_node;
        lsp_list_clone_inner(from->next, new_node);
    }
}

// Clone an existing list.
lsp_list_t* lsp_list_clone(lsp_list_t* l) {
    lsp_list_t* new = lsp_list_new();
    lsp_list_clone_inner(l, new);
    return new;
}

// Destroy a list, freeing the memory of all its nodes.
void lsp_list_destroy(lsp_list_t* l) {
    if (!l) return;
    lsp_list_t* next = l->next;
    free(l);
    lsp_list_destroy(next);
}

// Return the last element of the list.
lsp_list_t* lsp_list_end(lsp_list_t* l) {
    if (!l->next) return l;
    return lsp_list_end(l->next);
}

lsp_list_t* lsp_list_2tail(lsp_list_t* l) {
    if (l->next == NULL) return NULL; // list is 0 or 1 length; should never happen unless a 1-list is passed to the function
    if (l->next->next == NULL) return l; // this element is 2 away from end, return it
    return lsp_list_2tail(l->next);
}

void* lsp_list_foreach(void* (cb)(lsp_list_t*, void*));
    // todo: implement foreach

size_t lsp_list_length(lsp_list_t* l);

// Insert an element at the front of the list.
lsp_list_t* lsp_list_push(lsp_list_t* l, char el) {
    // handle empty list
    if (!l->value) {
        l->value = el;
        return l;
    }

    // copy the previous head into a new element and replace the original to keep the head address constant
    lsp_list_t* new = lsp_list_single(l->value);
    new->next = l->next;
    l->value = el;
    l->next = new;
    return l;
}

// Insert an element at the back of the list.
lsp_list_t* lsp_list_push_back(lsp_list_t* l, char el) {
    lsp_list_t* last = lsp_list_end(l);
    lsp_list_t* new = lsp_list_single(el);
    last->next = new;
    return l;
}

// this is head-preserving now
char lsp_list_pop(lsp_list_t* l) {
    char value = l->value; // get the value that will be "popped"
    if (l->next) {
        // set l to be the element after l
        lsp_list_t* old_next = l->next;
        l->value = l->next->value;
        l->next = l->next->next;
        // destroy l->next since it's no longer needed
        free(old_next);
    } else {
        l->value = 0;
    }
    return value;
}


char lsp_list_pop_back(lsp_list_t* l) {
    if (!l->next) { // 0 or 1 element list
        return l->value; // returns \0 for 0-el list
    }
    lsp_list_t* secondlast = lsp_list_2tail(l);
    char r = secondlast->next->value;
    free(secondlast->next);
    secondlast->next = NULL;
    return r;
}

void lsp_list_concat(lsp_list_t* left, lsp_list_t* right) {
    // right list empty
    if (!right->value) {
        return;
    }

    // left list empty (just set to right in that case)
    if (!left->value) {
        *left = *right;
        return;
    }

    lsp_list_t* left_end = lsp_list_end(left);
    left_end->next = right;
}

void lsp_list_print(lsp_list_t* l) {
    if (l && l->value) {
        putchar(l->value);
        lsp_list_print(l->next);
    }
}

bool lsp_list_numberize_inner(lsp_list_t* l, long long int *out, long long int mult) {
    if (!l) return true;

    if (l->value == '-') {
        *out *= -1;
        return true;
    }

    if (!isdigit(l->value)) {
        return false;
    }

    int digit = l->value - '0';
    long long int headroom = LLONG_MAX - digit * mult;
    if (headroom < 0) {
        return false;
    }

    *out += digit * mult;
    // fixme: check if mult*10 would overflow
    return lsp_list_numberize_inner(l->next, out, mult*10);
}

bool lsp_list_numberize(lsp_list_t *l, long long int *out) {
    *out = 0;
    return lsp_list_numberize_inner(l, out, 1);
}

void lsp_list_unnumberize_inner(lsp_list_t* list, long long num) {
    if (num == 0) return;

    char mod = num % 10 + '0';
    lsp_list_unnumberize_inner(list, num/10);
    lsp_list_push(list, mod);
}

lsp_list_t* lsp_list_unnumberize(long long int num) {
    if (num == 0) return lsp_list_single('0');

    lsp_list_t* new_node = lsp_list_new();
    if (num < 0) {
        lsp_list_push(new_node, '-');
        num *= -1;
    }
    lsp_list_unnumberize_inner(new_node, num);
    return new_node;
}
