#include <assert.h>
#include <stdio.h>

struct ListNode {
    int val;
    struct ListNode *next;
};
#include "solution.c"

static void assertNode(const struct ListNode *node, int value, const struct ListNode *next) {
    assert(node->val == value);
    assert(node->next == next);
}

static void exampleOne(void) {
    struct ListNode shared[] = {{8, &shared[1]}, {4, &shared[2]}, {5, NULL}};
    struct ListNode prefixA[] = {{4, &prefixA[1]}, {1, shared}};
    struct ListNode prefixB[] = {{5, &prefixB[1]}, {6, &prefixB[2]}, {1, shared}};

    assert(getIntersectionNode(prefixA, prefixB) == shared);
    assertNode(&prefixA[0], 4, &prefixA[1]);
    assertNode(&prefixA[1], 1, shared);
    assertNode(&prefixB[0], 5, &prefixB[1]);
    assertNode(&prefixB[1], 6, &prefixB[2]);
    assertNode(&prefixB[2], 1, shared);
    assertNode(&shared[0], 8, &shared[1]);
    assertNode(&shared[1], 4, &shared[2]);
    assertNode(&shared[2], 5, NULL);
}

static void exampleTwo(void) {
    struct ListNode shared[] = {{2, &shared[1]}, {4, NULL}};
    struct ListNode prefixA[] = {{1, &prefixA[1]}, {9, &prefixA[2]}, {1, shared}};
    struct ListNode prefixB = {3, shared};

    assert(getIntersectionNode(prefixA, &prefixB) == shared);
    assertNode(&prefixA[0], 1, &prefixA[1]);
    assertNode(&prefixA[1], 9, &prefixA[2]);
    assertNode(&prefixA[2], 1, shared);
    assertNode(&prefixB, 3, shared);
    assertNode(&shared[0], 2, &shared[1]);
    assertNode(&shared[1], 4, NULL);
}

static void exampleThree(void) {
    struct ListNode listA[] = {{2, &listA[1]}, {6, &listA[2]}, {4, NULL}};
    struct ListNode listB[] = {{1, &listB[1]}, {5, NULL}};

    assert(getIntersectionNode(listA, listB) == NULL);
    assertNode(&listA[0], 2, &listA[1]);
    assertNode(&listA[1], 6, &listA[2]);
    assertNode(&listA[2], 4, NULL);
    assertNode(&listB[0], 1, &listB[1]);
    assertNode(&listB[1], 5, NULL);
}

int main(void) {
    exampleOne();
    exampleTwo();
    exampleThree();
    puts("3/3 Examples passed");
    return 0;
}
