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
    struct ListNode nodes[] = {{3, &nodes[1]}, {2, &nodes[2]}, {0, &nodes[3]}, {-4, &nodes[1]}};

    assert(detectCycle(nodes) == &nodes[1]);
    assertNode(&nodes[0], 3, &nodes[1]);
    assertNode(&nodes[1], 2, &nodes[2]);
    assertNode(&nodes[2], 0, &nodes[3]);
    assertNode(&nodes[3], -4, &nodes[1]);
}

static void exampleTwo(void) {
    struct ListNode nodes[] = {{1, &nodes[1]}, {2, &nodes[0]}};

    assert(detectCycle(nodes) == &nodes[0]);
    assertNode(&nodes[0], 1, &nodes[1]);
    assertNode(&nodes[1], 2, &nodes[0]);
}

static void exampleThree(void) {
    struct ListNode node = {1, NULL};

    assert(detectCycle(&node) == NULL);
    assertNode(&node, 1, NULL);
}

int main(void) {
    exampleOne();
    exampleTwo();
    exampleThree();
    puts("3/3 Examples passed");
    return 0;
}
