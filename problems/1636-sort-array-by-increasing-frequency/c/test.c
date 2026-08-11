#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <uthash.h>

#include "solution.c"

static void runExample(int *nums, int numsSize, const int *expected) {
    int returnSize = 0;
    int *actual = frequencySort(nums, numsSize, &returnSize);

    assert(actual != NULL);
    assert(returnSize == numsSize);
    for (int i = 0; i < returnSize; ++i) {
        assert(actual[i] == expected[i]);
    }
    free(actual);
}

int main(void) {
    int example1[] = {1, 1, 2, 2, 2, 3};
    const int expected1[] = {3, 1, 1, 2, 2, 2};
    int example2[] = {2, 3, 1, 3, 2};
    const int expected2[] = {1, 3, 3, 2, 2};
    int example3[] = {-1, 1, -6, 4, 5, -6, 1, 4, 1};
    const int expected3[] = {5, -1, 4, 4, -6, -6, 1, 1, 1};

    runExample(example1, 6, expected1);
    runExample(example2, 5, expected2);
    runExample(example3, 9, expected3);

    puts("3/3 Examples passed");
    return 0;
}
