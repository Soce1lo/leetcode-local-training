#include "solution.c"
#include <assert.h>
#include <stdio.h>

int main(void) {
    char first[] = "()";
    char second[] = "()[]{}";
    char third[] = "(]";
    char fourth[] = "([])";
    char fifth[] = "([)]";
    assert(isValid(first));
    assert(isValid(second));
    assert(!isValid(third));
    assert(isValid(fourth));
    assert(!isValid(fifth));
    puts("5/5 Examples passed");
    return 0;
}
