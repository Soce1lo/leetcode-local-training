#include "solution.c"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void runExample(char *input, const char *expected, int length) {
    reverseString(input, length);
    assert(memcmp(input, expected, (size_t)length) == 0);
}

int main(void) {
    char first[] = {'h', 'e', 'l', 'l', 'o'};
    char second[] = {'H', 'a', 'n', 'n', 'a', 'h'};
    runExample(first, "olleh", 5);
    runExample(second, "hannaH", 6);
    puts("2/2 Examples passed");
    return 0;
}
