#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};
#include "solution.c"

static void runExample(const int *values, int size) {
    struct ListNode *nodes = size ? malloc((size_t)size * sizeof(*nodes)) : NULL;
    assert(size == 0 || nodes != NULL);
    for (int i = 0; i < size; ++i) {
        nodes[i].val = values[i];
        nodes[i].next = i + 1 < size ? &nodes[i + 1] : NULL;
    }
    struct ListNode *actual = reverseList(nodes);
    for (int i = 0; i < size; ++i) {
        assert(actual != NULL);
        assert(actual == &nodes[size - 1 - i]);
        assert(actual->val == values[size - 1 - i]);
        actual = actual->next;
    }
    assert(actual == NULL);
    free(nodes);
}

int main(void) {
    const int first[] = {1, 2, 3, 4, 5};
    const int second[] = {1, 2};
    runExample(first, 5);
    runExample(second, 2);
    runExample(NULL, 0);
    puts("3/3 Examples passed");
    return 0;
}
