#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <uthash.h>

#include "solution.c"

static void runExample(int *nums, int numsSize, int target, int first, int second) {
    int returnSize = 0;
    int *answer = twoSum(nums, numsSize, target, &returnSize);

    assert(answer != NULL);
    assert(returnSize == 2);
    assert(answer[0] == first);
    assert(answer[1] == second);
    free(answer);
}

int main(void) {
    int example1[] = {2, 7, 11, 15};
    int example2[] = {3, 2, 4};
    int example3[] = {3, 3};

    runExample(example1, 4, 9, 0, 1);
    runExample(example2, 3, 6, 1, 2);
    runExample(example3, 2, 6, 0, 1);

    puts("3/3 Examples passed");
    return 0;
}
