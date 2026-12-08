#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 50

typedef enum { head, entry } tagfield;

typedef struct matrix_node *matrix_pointer;

typedef struct {
    int row;
    int col;
    int value;
} entry_node;

struct matrix_node {
    matrix_pointer down;
    matrix_pointer right;
    tagfield tag;
    union {
        matrix_pointer next;
        entry_node entry;
    } u;
};

matrix_pointer hdnode[MAX_SIZE];
int node_count = 0;

matrix_pointer new_node() {
    matrix_pointer temp = malloc(sizeof(struct matrix_node));
    if (!temp) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    node_count++;
    return temp;
}

matrix_pointer mread() {
    int num_rows, num_cols, num_terms, num_heads, i;
    int row, col, value, current_row;
    matrix_pointer temp, last, node;

    printf("Enter number of rows, columns and nonzero terms: ");
    scanf("%d %d %d", &num_rows, &num_cols, &num_terms);

    num_heads = (num_cols > num_rows) ? num_cols : num_rows;

    node = new_node();
    node->tag = entry;
    node->u.entry.row = num_rows;
    node->u.entry.col = num_cols;

    if (!num_heads) {
        node->right = node;
    } else {
        for (i = 0; i < num_heads; i++) {
            temp = new_node();
            hdnode[i] = temp;
            hdnode[i]->tag = head;
            hdnode[i]->right = temp;
            hdnode[i]->u.next = temp;
        }

        current_row = 0;
        last = hdnode[0];

        printf("Enter row, column and value for %d terms (in row-major order):\n", num_terms);
        for (i = 0; i < num_terms; i++) {
            scanf("%d %d %d", &row, &col, &value);
            if (row > current_row) {
                last->right = hdnode[current_row];
                current_row = row;
                last = hdnode[row];
            }
            temp = new_node();
            temp->tag = entry;
            temp->u.entry.row = row;
            temp->u.entry.col = col;
            temp->u.entry.value = value;

            last->right = temp;
            last = temp;

            hdnode[col]->u.next->down = temp;
            hdnode[col]->u.next = temp;
        }

        last->right = hdnode[current_row];

        for (i = 0; i < num_cols; i++) {
            hdnode[i]->u.next->down = hdnode[i];
        }

        for (i = 0; i < num_heads - 1; i++) {
            hdnode[i]->u.next = hdnode[i + 1];
        }
        hdnode[num_heads - 1]->u.next = node;
        node->right = hdnode[0];
    }

    int expected = num_heads + num_terms + 1;
    printf("\nTotal nodes allocated: %d (Expected max(rows,cols) + terms + 1 = %d)\n", node_count, expected);

    return node;
}

void mwrite(matrix_pointer node) {
    int i, j;
    int rows = node->u.entry.row;
    int cols = node->u.entry.col;
    matrix_pointer temp, head_ptr = node->right;

    printf("\nSparse Matrix (%d x %d):\n", rows, cols);
    for (i = 0; i < rows; i++) {
        temp = head_ptr->right;
        for (j = 0; j < cols; j++) {
            if (temp != head_ptr && temp->u.entry.col == j) {
                printf("%4d ", temp->u.entry.value);
                temp = temp->right;
            } else {
                printf("%4d ", 0);
            }
        }
        printf("\n");
        head_ptr = head_ptr->u.next;
    }
}

void col_sums(matrix_pointer node) {
    int cols = node->u.entry.col;
    matrix_pointer temp, head_ptr = node->right;

    printf("\nColumn Sums:\n");
    for (int j = 0; j < cols; j++) {
        int sum = 0;
        temp = head_ptr->down;
        while (temp != head_ptr) {
            sum += temp->u.entry.value;
            temp = temp->down;
        }
        printf("Column %d sum = %d\n", j, sum);
        head_ptr = head_ptr->u.next;
    }
}

int main() {
    matrix_pointer mat = mread();
    mwrite(mat);
    col_sums(mat);
    return 0;
}
