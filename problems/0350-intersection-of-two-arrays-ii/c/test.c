#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include <uthash.h>

#include "solution.c"

static int countValue(const int *values, int valuesSize, int value) {
    int count = 0;

    for (int i = 0; i < valuesSize; ++i) {
        if (values[i] == value) {
            ++count;
        }
    }
    return count;
}

static void runExample(int *nums1, int nums1Size, int *nums2, int nums2Size, const int *expected,
                       int expectedSize) {
    int returnSize = 0;
    int *actual = intersect(nums1, nums1Size, nums2, nums2Size, &returnSize);

    assert(actual != NULL);
    assert(returnSize == expectedSize);
    for (int i = 0; i < expectedSize; ++i) {
        assert(countValue(actual, returnSize, expected[i]) ==
               countValue(expected, expectedSize, expected[i]));
    }
    free(actual);
}

int main(void) {
    int example1Nums1[] = {1, 2, 2, 1};
    int example1Nums2[] = {2, 2};
    const int expected1[] = {2, 2};
    int example2Nums1[] = {4, 9, 5};
    int example2Nums2[] = {9, 4, 9, 8, 4};
    const int expected2[] = {4, 9};

    runExample(example1Nums1, 4, example1Nums2, 2, expected1, 2);
    runExample(example2Nums1, 3, example2Nums2, 5, expected2, 2);

    puts("2/2 Examples passed");
    return 0;
}
