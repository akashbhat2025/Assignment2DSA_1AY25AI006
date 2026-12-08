#include <stdio.h>
#include <stdlib.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE];
int top[MAX_STACKS];
int boundary[MAX_STACKS + 1];
int n;

void print_state() {
    printf("top[]     : ");
    for (int i = 0; i < n; i++) printf("%d ", top[i]);
    printf("\nboundary[]: ");
    for (int i = 0; i <= n; i++) printf("%d ", boundary[i]);
    printf("\nmemory[]  : ");
    for (int i = 0; i < MEMORY_SIZE; i++) {
        int occupied = 0;
        for (int s = 0; s < n; s++) {
            if (i > boundary[s] && i <= top[s]) {
                printf("%d ", memory[i]);
                occupied = 1;
                break;
            }
        }
        if (!occupied) printf("_ ");
    }
    printf("\n\n");
}

void stack_full(int i, int item) {
    int j, k;

    for (j = i + 1; j < n; j++) {
        if (top[j] < boundary[j + 1]) {
            for (k = top[j]; k > boundary[i + 1]; k--) {
                memory[k + 1] = memory[k];
            }
            for (k = i + 1; k <= j; k++) {
                boundary[k]++;
                top[k]++;
            }
            memory[++top[i]] = item;
            printf("Shifted right to push %d into stack %d\n", item, i);
            return;
        }
    }

    for (j = i - 1; j >= 0; j--) {
        if (top[j] < boundary[j + 1]) {
            for (k = boundary[j + 1] + 1; k <= top[i]; k++) {
                memory[k - 1] = memory[k];
            }
            for (k = j + 1; k <= i; k++) {
                boundary[k]--;
                top[k]--;
            }
            memory[++top[i]] = item;
            printf("Shifted left to push %d into stack %d\n", item, i);
            return;
        }
    }

    printf("Error: memory full! Cannot push %d\n", item);
}

void add(int i, int item) {
    if (top[i] == boundary[i + 1]) {
        stack_full(i, item);
    } else {
        memory[++top[i]] = item;
        printf("Pushed %d onto stack %d\n", item, i);
    }
    print_state();
}

void delete_item(int i) {
    if (top[i] == boundary[i]) {
        printf("Stack %d is empty!\n", i);
    } else {
        printf("Popped %d from stack %d\n", memory[top[i]--], i);
    }
    print_state();
}

int main() {
    int choice, s, item;

    printf("Enter number of stacks (1 to %d): ", MAX_STACKS);
    scanf("%d", &n);

    top[0] = boundary[0] = -1;
    for (int i = 1; i < n; i++) {
        top[i] = boundary[i] = (MEMORY_SIZE / n) * i - 1;
    }
    boundary[n] = MEMORY_SIZE - 1;

    print_state();

    while (1) {
        printf("1. Push (add)\n2. Pop (delete)\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter stack index (0 to %d) and item: ", n - 1);
                scanf("%d %d", &s, &item);
                if (s >= 0 && s < n) add(s, item);
                break;
            case 2:
                printf("Enter stack index (0 to %d): ", n - 1);
                scanf("%d", &s);
                if (s >= 0 && s < n) delete_item(s);
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
