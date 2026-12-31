#include <assert.h>
#include <stddef.h>
#include <stdio.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};
#include "solution.c"

int main(void) {
    struct TreeNode left = {9, NULL, NULL};
    struct TreeNode lowerLeft = {15, NULL, NULL};
    struct TreeNode lowerRight = {7, NULL, NULL};
    struct TreeNode right = {20, &lowerLeft, &lowerRight};
    struct TreeNode root = {3, &left, &right};
    assert(maxDepth(&root) == 3);

    struct TreeNode child = {2, NULL, NULL};
    struct TreeNode second = {1, NULL, &child};
    assert(maxDepth(&second) == 2);
    puts("2/2 Examples passed");
    return 0;
}
