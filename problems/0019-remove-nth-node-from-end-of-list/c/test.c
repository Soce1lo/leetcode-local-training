#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};
#include "solution.c"

static void runExample(const int *values, int size, int n, const int *expected, int expectedSize) {
    struct ListNode *head = NULL;
    for (int i = size; i > 0; --i) {
        struct ListNode *node = malloc(sizeof(*node));
        assert(node != NULL);
        node->val = values[i - 1];
        node->next = head;
        head = node;
    }

    struct ListNode *result = removeNthFromEnd(head, n);
    const struct ListNode *actual = result;
    for (int i = 0; i < expectedSize; ++i) {
        assert(actual != NULL);
        assert(actual->val == expected[i]);
        actual = actual->next;
    }
    assert(actual == NULL);

    while (result != NULL) {
        struct ListNode *next = result->next;
        free(result);
        result = next;
    }
}

int main(void) {
    const int first[] = {1, 2, 3, 4, 5};
    const int firstExpected[] = {1, 2, 3, 5};
    const int second[] = {1};
    const int third[] = {1, 2};
    const int thirdExpected[] = {1};
    runExample(first, 5, 2, firstExpected, 4);
    runExample(second, 1, 1, NULL, 0);
    runExample(third, 2, 1, thirdExpected, 1);
    puts("3/3 Examples passed");
    return 0;
}
