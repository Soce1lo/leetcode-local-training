#include <stdlib.h>
// #include "test.c" // 编译时需删除

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode *reverseList(struct ListNode *head) {
    /* TODO: 独立实现。 */
    // 迭代方式
    if (head == NULL || head->next == NULL) {
        return head;
    }
    struct ListNode *p = head;
    struct ListNode *tmp = NULL;
    struct ListNode *q = NULL;
    while (p->next != NULL) {
        q = p->next;
        p->next = tmp;
        tmp = p;
        p = q;
    }
    p->next = tmp;
    return p;
}
