#include <stdbool.h>
#include <string.h>

#define STACK_INVILAD 0

bool isValid(char *s) {
    (void)s;
    /* TODO: 独立实现。 */
    int stackSize = strlen(s);
    int stack[stackSize];
    int idx = 0;
    for (int i = 0; i < stackSize; ++i) {
        if (s[i] == '(' || s[i] == '[' || s[i] == '{') {
            if (s[i] == '(') {
                stack[idx++] = 1;
            } else if (s[i] == '[') {
                stack[idx++] = 2;
            } else if (s[i] == '{') {
                stack[idx++] = 3;
            }
        } else {
            if (s[i] == ')' && stack[idx] != 1) {
                break;
            } else if (s[i] == ']' && stack[idx] != 2) {
                break;
            } else if (s[i] == '}' && stack[idx] != 3) {
                break;
            }
            stack[idx--] = STACK_INVILAD;
        }
    }

    if (idx == 0) {
        return true;
    }

    return false;
}
