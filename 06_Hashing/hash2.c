#include <stdio.h>
#define SIZE 10

int main() {
    int hash[SIZE][10] = {0};
    int count[SIZE] = {0};
    int n, key, index;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (int i = 0; i < n; i++) {
        scanf("%d", &key);
        index = key % SIZE;
        hash[index][count[index]++] = key;
    }

    printf("Hash Table:\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%d: ", i);

        for (int j = 0; j < count[i]; j++)
            printf("%d -> ", hash[i][j]);

        printf("NULL\n");
    }

    return 0;
}