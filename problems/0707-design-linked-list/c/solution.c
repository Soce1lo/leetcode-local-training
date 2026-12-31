#include <stdlib.h>

typedef struct {
    int placeholder; /* TODO: 设计对象状态，替换占位字段。 */
} MyLinkedList;

MyLinkedList *myLinkedListCreate(void) {
    /* TODO: 独立实现。 */
    return NULL;
}

int myLinkedListGet(MyLinkedList *obj, int index) {
    /* TODO: 独立实现。 */
    (void)obj;
    (void)index;
    return -1;
}

void myLinkedListAddAtHead(MyLinkedList *obj, int val) {
    /* TODO: 独立实现。 */
    (void)obj;
    (void)val;
}

void myLinkedListAddAtTail(MyLinkedList *obj, int val) {
    /* TODO: 独立实现。 */
    (void)obj;
    (void)val;
}

void myLinkedListAddAtIndex(MyLinkedList *obj, int index, int val) {
    /* TODO: 独立实现。 */
    (void)obj;
    (void)index;
    (void)val;
}

void myLinkedListDeleteAtIndex(MyLinkedList *obj, int index) {
    /* TODO: 独立实现。 */
    (void)obj;
    (void)index;
}

void myLinkedListFree(MyLinkedList *obj) {
    /* TODO: 独立实现。 */
    (void)obj;
}

/**
 * Your MyLinkedList struct will be instantiated and called as such:
 * MyLinkedList* obj = myLinkedListCreate(void);
 * int param_1 = myLinkedListGet(obj, index);

 * myLinkedListAddAtHead(obj, val);

 * myLinkedListAddAtTail(obj, val);

 * myLinkedListAddAtIndex(obj, index, val);

 * myLinkedListDeleteAtIndex(obj, index);

 * myLinkedListFree(obj);
*/
