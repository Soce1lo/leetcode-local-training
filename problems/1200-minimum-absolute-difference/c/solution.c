/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
#include <limits.h>
#include <stdlib.h>

static int cmp_int_asc(const void *lhs, const void *rhs)
{
    int a = *(const int *)lhs;
    int b = *(const int *)rhs;
    return (a > b) - (a < b);
}

static void freeRows(int **rows, int rowCount)
{
    for (int i = 0; i < rowCount; ++i)
    {
        free(rows[i]);
    }
}

int **minimumAbsDifference(int *arr, int arrSize, int *returnSize, int **returnColumnSizes)
{
    *returnSize = 0;
    *returnColumnSizes = NULL;

    qsort(arr, (size_t)arrSize, sizeof(*arr), cmp_int_asc);
    int minAbs = INT_MAX;
    int count = 0;
    int **res = malloc((size_t)(arrSize - 1) * sizeof(*res));
    if (res == NULL)
    {
        return NULL;
    }

    for (int i = 1; i < arrSize; ++i)
    {
        int tmp = arr[i] - arr[i - 1];
        if (tmp < minAbs)
        {
            minAbs = tmp;
            freeRows(res, count);
            count = 0;
        }

        if (tmp == minAbs)
        {
            res[count] = malloc(2 * sizeof(*res[count]));
            if (res[count] == NULL)
            {
                freeRows(res, count);
                free(res);
                return NULL;
            }
            res[count][0] = arr[i - 1];
            res[count][1] = arr[i];
            ++count;
        }
    }

    int *columnSizes = malloc((size_t)count * sizeof(*columnSizes));
    if (columnSizes == NULL)
    {
        freeRows(res, count);
        free(res);
        return NULL;
    }

    for (int i = 0; i < count; ++i)
    {
        columnSizes[i] = 2;
    }

    *returnSize = count;
    *returnColumnSizes = columnSizes;
    return res;
}
