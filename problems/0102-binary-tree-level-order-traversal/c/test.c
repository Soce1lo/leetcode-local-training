#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};
#include "solution.c"

static void runExample(struct TreeNode *root, const int *expected, const int *widths, int rows) {
    int count = 0;
    int *columns = NULL;
    int **actual = levelOrder(root, &count, &columns);
    assert(count == rows);
    assert(rows == 0 || (actual != NULL && columns != NULL));
    int offset = 0;
    for (int i = 0; i < rows; ++i) {
        assert(columns[i] == widths[i]);
        assert(actual[i] != NULL);
        for (int j = 0; j < columns[i]; ++j) {
            assert(actual[i][j] == expected[offset++]);
        }
        free(actual[i]);
    }
    free(actual);
    free(columns);
}

int main(void) {
    struct TreeNode left = {9, NULL, NULL};
    struct TreeNode lowerLeft = {15, NULL, NULL};
    struct TreeNode lowerRight = {7, NULL, NULL};
    struct TreeNode right = {20, &lowerLeft, &lowerRight};
    struct TreeNode root = {3, &left, &right};
    const int expected[] = {3, 9, 20, 15, 7};
    const int widths[] = {1, 2, 2};
    runExample(&root, expected, widths, 3);
    struct TreeNode single = {1, NULL, NULL};
    const int singleExpected[] = {1};
    const int singleWidth[] = {1};
    runExample(&single, singleExpected, singleWidth, 1);
    runExample(NULL, NULL, NULL, 0);
    puts("3/3 Examples passed");
    return 0;
}
