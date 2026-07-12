#include <stdlib.h>

static int compareIntervals(const void *left, const void *right)
{
    const int *leftInterval = *(const int *const *)left;
    const int *rightInterval = *(const int *const *)right;

    if (leftInterval[0] < rightInterval[0])
    {
        return -1;
    }
    if (leftInterval[0] > rightInterval[0])
    {
        return 1;
    }
    return 0;
}

int **merge(int **intervals, int intervalsSize, int *intervalsColSize, int *returnSize,
            int **returnColumnSizes)
{
    (void)intervalsColSize;
    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (intervalsSize == 0)
    {
        return NULL;
    }

    qsort(intervals, (size_t)intervalsSize, sizeof(*intervals), compareIntervals);

    int **result = malloc((size_t)intervalsSize * sizeof(*result));
    int *columnSizes = malloc((size_t)intervalsSize * sizeof(*columnSizes));
    if (result == NULL || columnSizes == NULL)
    {
        free(result);
        free(columnSizes);
        return NULL;
    }

    for (int i = 0; i < intervalsSize; ++i)
    {
        if (*returnSize == 0 || intervals[i][0] > result[*returnSize - 1][1])
        {
            result[*returnSize] = malloc(2U * sizeof(*result[*returnSize]));
            if (result[*returnSize] == NULL)
            {
                for (int j = 0; j < *returnSize; ++j)
                {
                    free(result[j]);
                }
                free(result);
                free(columnSizes);
                *returnSize = 0;
                return NULL;
            }
            result[*returnSize][0] = intervals[i][0];
            result[*returnSize][1] = intervals[i][1];
            columnSizes[*returnSize] = 2;
            ++(*returnSize);
        }
        else if (intervals[i][1] > result[*returnSize - 1][1])
        {
            result[*returnSize - 1][1] = intervals[i][1];
        }
    }

    *returnColumnSizes = columnSizes;
    return result;
}
