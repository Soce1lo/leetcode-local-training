#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "solution.c"

static void runExample(int input[][2], int inputSize, const int expected[][2], int expectedSize)
{
    int **intervals = malloc((size_t)inputSize * sizeof(*intervals));
    int *columnSizes = malloc((size_t)inputSize * sizeof(*columnSizes));
    assert(intervals != NULL);
    assert(columnSizes != NULL);

    for (int i = 0; i < inputSize; ++i)
    {
        intervals[i] = input[i];
        columnSizes[i] = 2;
    }

    int returnSize = 0;
    int *returnColumnSizes = NULL;
    int **actual = merge(intervals, inputSize, columnSizes, &returnSize, &returnColumnSizes);

    assert(actual != NULL);
    assert(returnSize == expectedSize);
    for (int i = 0; i < returnSize; ++i)
    {
        assert(returnColumnSizes[i] == 2);
        assert(actual[i][0] == expected[i][0]);
        assert(actual[i][1] == expected[i][1]);
        free(actual[i]);
    }

    free(actual);
    free(returnColumnSizes);
    free(columnSizes);
    free(intervals);
}

int main(void)
{
    int example1[][2] = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    const int expected1[][2] = {{1, 6}, {8, 10}, {15, 18}};
    int example2[][2] = {{1, 4}, {4, 5}};
    const int expected2[][2] = {{1, 5}};

    runExample(example1, 4, expected1, 3);
    runExample(example2, 2, expected2, 1);

    puts("2/2 Examples passed");
    return 0;
}
