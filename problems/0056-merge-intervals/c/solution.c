#include <stdlib.h>

static int compareIntervals(const void *left, const void *right) {
    const int *leftInterval = *(const int *const *)left;
    const int *rightInterval = *(const int *const *)right;

    if (leftInterval[0] < rightInterval[0]) {
        return -1;
    }
    if (leftInterval[0] > rightInterval[0]) {
        return 1;
    }
    return 0;
}

int **merge(int **intervals, int intervalsSize, int *intervalsColSize, int *returnSize,
            int **returnColumnSizes) {
    (void)intervalsColSize;
    *returnSize = 0;
    *returnColumnSizes = NULL;
    qsort(intervals, intervalsSize, sizeof(*intervals), compareIntervals);

    int **result = malloc(
        sizeof(*result) *
        intervalsSize); // 这里初始化了外层，内层每个元素固定为2的数组还没有初始化，等后面真插入的时候再初始化
    int *returnColumn =
        malloc(sizeof(*returnColumn) * intervalsSize); // sizeof 里面填int 和 *int的区别有点绕

    for (int i = 0; i < intervalsSize; ++i) {
        // 原设计里的条件，最精髓的是 第一个 *returnSize == 0
        // 这个条件让第一次查询可以不用遵循后面的条件
        // 这个设计非常巧妙，值得留意
        if (*returnSize == 0 || intervals[i][0] > result[*returnSize - 1][1]) {
            // 实在是有意思，returnSize也可以理解为当前合并区间的开头，这样i可以向后查询，但是这个变量一直记录了当前待合并区间
            // 这个分支说明区间需要分开
            result[*returnSize] = malloc(2U * sizeof(**result));
            result[*returnSize][0] = intervals[i][0];
            result[*returnSize][1] = intervals[i][1];
            returnColumn[*returnSize] = 2;
            ++(*returnSize);

        } else if(intervals[i][1] > result[*returnSize - 1][1]) {
            //上一个分支是出现脱离区间的候选
            // 这个分支的意思是只要还没有脱离当前区间，就只需要当前可合并的区间会不会拓展当前的区间即可
            result[*returnSize - 1][1] = intervals[i][1];

        }
    }
    *returnColumnSizes = returnColumn;
    return result;
}
