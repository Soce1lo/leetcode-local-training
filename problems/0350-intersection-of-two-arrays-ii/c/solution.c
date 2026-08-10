/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct NumberEntry {
    int number;
    int count;
    UT_hash_handle hh;
} NumberEntry;

static void freeTable(NumberEntry **table) {
    NumberEntry *entry = NULL;
    NumberEntry *temporary = NULL;

    HASH_ITER(hh, *table, entry, temporary) {
        HASH_DEL(*table, entry);
        free(entry);
    }
}

int *intersect(int *nums1, int nums1Size, int *nums2, int nums2Size, int *returnSize) {
    // 遍历数组1建立hash表和number的count
    NumberEntry *tab = NULL;
    for (int i = 0; i < nums1Size; ++i) {
        NumberEntry *el;
        HASH_FIND_INT(tab, &nums1[i], el);
        if (el == NULL) {
            el = (NumberEntry *)malloc(sizeof(*el));
            el->number = nums1[i];
            el->count = 1;
            HASH_ADD_INT(tab, number, el);
        } else {
            el->count++;
        }
    }
    // 遍历数组2--出现次数
    int size = (nums1Size > nums2Size) ? nums2Size : nums1Size;
    int *res = (int *)malloc(sizeof(int) * size);
    *returnSize = 0;
    for (int i = 0; i < nums2Size; ++i) {
        NumberEntry *el;
        HASH_FIND_INT(tab, &nums2[i], el);
        if (el != NULL && el->count > 0) {
            res[(*returnSize)++] = nums2[i];
            --el->count;
            if (el->count == 0) {
                HASH_DEL(tab, el);
                free(el);
            }
        }
    }

    freeTable(&tab);
    return res;
}
