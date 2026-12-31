#include <assert.h>
#include <stddef.h>
#include <stdio.h>

struct ListNode {
    int val;
    struct ListNode *next;
};
#include "solution.c"

static void runExample(struct ListNode *nodes, size_t count, const size_t *expectedOrder) {
    for (size_t i = 0; i < count; ++i) {
        nodes[i].val = (int)i + 1;
        nodes[i].next = i + 1 < count ? &nodes[i + 1] : NULL;
    }

    struct ListNode *result = swapPairs(nodes);
    for (size_t i = 0; i < count; ++i) {
        size_t index = expectedOrder[i];
        assert(result == &nodes[index]);
        assert(result->val == (int)index + 1);
        result = result->next;
    }
    assert(result == NULL);
}

int main(void) {
    struct ListNode first[4];
    const size_t firstOrder[] = {1, 0, 3, 2};
    runExample(first, 4, firstOrder);

    runExample(NULL, 0, NULL);

    struct ListNode third[1];
    const size_t thirdOrder[] = {0};
    runExample(third, 1, thirdOrder);

    struct ListNode fourth[3];
    const size_t fourthOrder[] = {1, 0, 2};
    runExample(fourth, 3, fourthOrder);

    puts("4/4 Examples passed");
    return 0;
}
