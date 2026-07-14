#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "solution.c"

static void freeResult(int **result, int resultSize, int *columnSizes)
{
    for (int i = 0; i < resultSize; ++i)
    {
        free(result[i]);
    }
    free(result);
    free(columnSizes);
}

static void runExample(int *arr, int arrSize, const int expected[][2], int expectedSize)
{
    int returnSize = 0;
    int *returnColumnSizes = NULL;
    int **actual = minimumAbsDifference(arr, arrSize, &returnSize, &returnColumnSizes);

    assert(actual != NULL);
    assert(returnColumnSizes != NULL);
    assert(returnSize == expectedSize);
    for (int i = 0; i < returnSize; ++i)
    {
        assert(returnColumnSizes[i] == 2);
        assert(actual[i][0] == expected[i][0]);
        assert(actual[i][1] == expected[i][1]);
    }
    freeResult(actual, returnSize, returnColumnSizes);
}

int main(void)
{
    int example1[] = {4, 2, 1, 3};
    const int expected1[][2] = {{1, 2}, {2, 3}, {3, 4}};
    int example2[] = {1, 3, 6, 10, 15};
    const int expected2[][2] = {{1, 3}};
    int example3[] = {3, 8, -10, 23, 19, -4, -14, 27};
    const int expected3[][2] = {{-14, -10}, {19, 23}, {23, 27}};

    runExample(example1, 4, expected1, 3);
    runExample(example2, 5, expected2, 1);
    runExample(example3, 8, expected3, 3);

    puts("3/3 Examples passed");
    return 0;
}
