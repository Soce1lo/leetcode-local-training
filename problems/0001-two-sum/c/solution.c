#include <stdlib.h>

#include "uthash.h"

struct NumberIndex
{
    int number;
    int index;
    UT_hash_handle hh;
};

static void freeNumberIndex(struct NumberIndex **table)
{
    struct NumberIndex *entry = NULL;
    struct NumberIndex *temporary = NULL;

    HASH_ITER(hh, *table, entry, temporary)
    {
        HASH_DEL(*table, entry);
        free(entry);
    }
}

int *twoSum(int *nums, int numsSize, int target, int *returnSize)
{
    struct NumberIndex *table = NULL;

    *returnSize = 0;
    for (int i = 0; i < numsSize; ++i)
    {
        int complement = target - nums[i];
        struct NumberIndex *found = NULL;
        HASH_FIND_INT(table, &complement, found);

        if (found != NULL)
        {
            int *answer = malloc(2U * sizeof(*answer));
            if (answer == NULL)
            {
                freeNumberIndex(&table);
                return NULL;
            }

            answer[0] = found->index;
            answer[1] = i;
            *returnSize = 2;
            freeNumberIndex(&table);
            return answer;
        }

        struct NumberIndex *entry = malloc(sizeof(*entry));
        if (entry == NULL)
        {
            freeNumberIndex(&table);
            return NULL;
        }
        entry->number = nums[i];
        entry->index = i;
        HASH_ADD_INT(table, number, entry);
    }

    freeNumberIndex(&table);
    return NULL;
}
