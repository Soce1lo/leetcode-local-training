#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "solution.c"

int main(void) {
    MyLinkedList *list = myLinkedListCreate();
    assert(list != NULL);
    myLinkedListAddAtHead(list, 1);
    myLinkedListAddAtTail(list, 3);
    myLinkedListAddAtIndex(list, 1, 2);
    assert(myLinkedListGet(list, 1) == 2);
    myLinkedListDeleteAtIndex(list, 1);
    assert(myLinkedListGet(list, 1) == 3);
    myLinkedListFree(list);
    puts("1/1 Examples passed");
    return 0;
}
