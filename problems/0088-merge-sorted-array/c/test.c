#include <assert.h>
#include <stdio.h>

#include "solution.c"

static void runExample(int *nums1, int nums1Size, int m, int *nums2, int nums2Size, int n,
                       const int *expected)
{
    merge(nums1, nums1Size, m, nums2, nums2Size, n);

    for (int i = 0; i < nums1Size; ++i)
    {
        assert(nums1[i] == expected[i]);
    }
}

int main(void)
{
    int example1Nums1[] = {1, 2, 3, 0, 0, 0};
    int example1Nums2[] = {2, 5, 6};
    const int expected1[] = {1, 2, 2, 3, 5, 6};
    int example2Nums1[] = {1};
    int example2Nums2 = 0;
    const int expected2[] = {1};
    int example3Nums1[] = {0};
    int example3Nums2[] = {1};
    const int expected3[] = {1};

    runExample(example1Nums1, 6, 3, example1Nums2, 3, 3, expected1);
    runExample(example2Nums1, 1, 1, &example2Nums2, 0, 0, expected2);
    runExample(example3Nums1, 1, 0, example3Nums2, 1, 1, expected3);

    puts("3/3 Examples passed");
    return 0;
}
