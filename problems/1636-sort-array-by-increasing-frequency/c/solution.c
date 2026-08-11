/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
#include <stdlib.h>

typedef struct FrequencyItem {
    int value;
    int frequency;
    UT_hash_handle hh;

} FrequencyItem;

static int cmp_item(const void *lhs, const void *rhs) {
    const struct FrequencyItem *a = lhs;
    const struct FrequencyItem *b = rhs;
    /* frequency 小的排前面 */
    if (a->frequency != b->frequency) {
        return (a->frequency > b->frequency) - (a->frequency < b->frequency);
    }

    /* frequency 相同时，value 大的排前面 */
    return (b->value > a->value) - (b->value < a->value);
}

int *frequencySort(int *nums, int numsSize, int *returnSize) {
    FrequencyItem *tab = NULL;
    *returnSize = numsSize;
    int *res = (int *)malloc(sizeof(int) * numsSize);
    for (int i = 0; i < numsSize; ++i) {
        FrequencyItem *el;
        HASH_FIND_INT(tab, &nums[i], el);
        if (el == NULL) {
            el = (FrequencyItem *)malloc(sizeof(*el));
            el->value = nums[i];
            el->frequency = 1;
            HASH_ADD_INT(tab, value, el);
        } else {
            el->frequency++;
        }
    }
    HASH_SORT(tab, cmp_item);
    FrequencyItem *el;
    FrequencyItem *tmp;
    int i = 0;
    HASH_ITER(hh, tab, el, tmp) {
        do {
            res[i++] = el->value;
            el->frequency--;
        } while (el->frequency > 0);
        HASH_DEL(tab, el);
        free(el);
    }
    return res;
}
