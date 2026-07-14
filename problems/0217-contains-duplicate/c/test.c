#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "solution.c"

static void runExample(int *nums, int numsSize, bool except)
{
    bool answer = containsDuplicate(nums, numsSize);
    assert(answer == except);
}

int main(void)
{
    int example1[] = {1, 2, 3, 1};
    int example2[] = {1, 2, 3, 4};
    int example3[] = {1, 1, 1, 3, 3, 4, 3, 2, 4, 2};

    runExample(example1, 4, true);
    runExample(example2, 4, false);
    runExample(example3, 10, true);

    puts("3/3 Examples passed");
    return 0;
}
