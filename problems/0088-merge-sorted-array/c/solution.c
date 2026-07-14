#include <stdlib.h>

void merge(int *nums1, int nums1Size, int m, int *nums2, int nums2Size, int n)
{
    (void)nums1Size;
    (void)nums2Size;

    // l r 分别指向各自数组的当前检索位置
    int l = m - 1;
    int r = n - 1;
    // 指向nums1的末尾;
    // 这里因为m+n有可能不等于nums1的大小，所以改为m+n-1
    int final = m + n - 1; // 指向nums1的末尾（不一定）;

    while (final >= 0)
    {
        if (l < 0)
        {
            nums1[final] = nums2[r--];
        }
        else if (r < 0)
        {
            nums1[final] = nums1[l--];
        }
        else if (nums1[l] >= nums2[r])
        {
            nums1[final] = nums1[l--];
        }
        else
        {
            nums1[final] = nums2[r--];
        }
        final--;
    }
}
