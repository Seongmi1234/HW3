#include <stdio.h>
#include <string.h>

#define MAX 64

int div16(int num[], int len, int quot[]) {
    int rem = 0;
    for (int i = len - 1; i >= 0; i--) {
        int cur = rem * 10 + num[i];
        quot[i] = cur / 16;
        rem = cur % 16;
    }
    while (len > 1 && quot[len - 1] == 0) len--;
    return rem;
}

int main(void) {
    char A[] = "100000";
    char B[] = "100000";

    int lenA = strlen(A);
    int lenB = strlen(B);

    int a[MAX] = {0};
    int b[MAX] = {0};

    for (int i = 0; i < lenA; i++) a[i] = A[lenA - 1 - i] - '0';
    for (int i = 0; i < lenB; i++) b[i] = B[lenB - 1 - i] - '0';

    int r[MAX] = {0};
    for (int i = 0; i < lenA; i++)
        for (int j = 0; j < lenB; j++)
            r[i + j] += a[i] * b[j];

    for (int i = 0; i < MAX; i++)
        if (r[i] >= 10) {
            r[i + 1] += r[i] / 10;
            r[i] %= 10;
        }

    int len = MAX - 1;
    while (len > 0 && r[len] == 0) len--;

    char hex[128];
    int hlen = 0;

    int tmp[MAX];
    for (int i = 0; i <= len; i++) tmp[i] = r[i];
    int tl = len + 1;

    while (1) {
        int q[MAX];
        int rem = div16(tmp, tl, q);

        hex[hlen++] = (rem < 10) ? ('0' + rem) : ('a' + rem - 10);

        int allZero = 1;
        for (int i = 0; i < tl; i++)
            if (q[i] != 0) { allZero = 0; break; }

        if (allZero) break;

        for (int i = 0; i < tl; i++) tmp[i] = q[i];
        while (tl > 1 && tmp[tl - 1] == 0) tl--;
    }

    printf("HEX = 0x");
    for (int i = hlen - 1; i >= 0; i--) putchar(hex[i]);
    putchar('\n');

    return 0;
}
