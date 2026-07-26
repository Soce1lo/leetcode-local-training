#include "uthash.h"
#include <stdbool.h>
#include <stdlib.h>
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
typedef struct NumberEntry {
    int number;
    bool flag;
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

int *intersection(int *nums1, int nums1Size, int *nums2, int nums2Size, int *returnSize) {
    // 选择短数组建立hash表
    int *p = NULL; // 短数组
    int *q = NULL; // 长数组
    int pSize = 0;
    int qSize = 0;
    int resSize = 0;
    if (nums1Size > nums2Size) {
        p = nums2;
        q = nums1;
        pSize = nums2Size;
        qSize = nums1Size;
    } else {
        p = nums1;
        q = nums2;
        pSize = nums1Size;
        qSize = nums2Size;
    }
    NumberEntry *tab = NULL;
    for (int i = 0; i < pSize; ++i) {
        NumberEntry *t;
        HASH_FIND_INT(tab, &p[i], t);
        if (t == NULL) {
            NumberEntry *el = malloc(sizeof(*el));
            if (el == NULL) {
                freeTable(&tab);
                *returnSize = 0;
                return NULL;
            }
            el->number = p[i];
            el->flag = false;
            HASH_ADD_INT(tab, number, el);
        }
    }
    // 遍历长数组查询交集元素
    for (int i = 0; i < qSize; ++i) {
        NumberEntry *el;
        HASH_FIND_INT(tab, &q[i], el);
        if (el != NULL && !el->flag) {
            el->flag = true;
            resSize++;
        }
    }
    // 创建交集长度数组，将元素写入
    int idx = 0;
    int *res = malloc(sizeof(int) * resSize);
    if (res == NULL) {
        freeTable(&tab);
        *returnSize = 0;
        return NULL;
    }
    NumberEntry *el = NULL;
    NumberEntry *tmp = NULL;
    HASH_ITER(hh, tab, el, tmp) {
        if (el->flag) {
            res[idx++] = el->number;
        }
    }
    freeTable(&tab);
    *returnSize = resSize;
    return res;
}
