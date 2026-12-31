void reverseString(char *s, int sSize) {
    (void)s;
    (void)sSize;
    /* TODO: 独立实现。 */
    int idx = sSize / 2;
    for (int i = 0; i < idx; ++i) {
        char tmp;
        tmp = s[i];
        s[i] = s[sSize - i - 1];
        s[sSize - i - 1] = tmp;
    }
}
