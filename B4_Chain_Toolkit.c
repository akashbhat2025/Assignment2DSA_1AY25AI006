#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node *list_pointer;
typedef struct node {
    int data;
    list_pointer link;
} node;

typedef struct cnode *cpointer;
typedef struct cnode {
    char ch;
    cpointer link;
} cnode;

list_pointer create_node(int data) {
    list_pointer temp = malloc(sizeof(node));
    temp->data = data;
    temp->link = NULL;
    return temp;
}

void insert_front(list_pointer *ptr, int data) {
    list_pointer temp = create_node(data);
    temp->link = *ptr;
    *ptr = temp;
}

void insert_end(list_pointer *ptr, int data) {
    list_pointer temp = create_node(data);
    if (*ptr == NULL) {
        *ptr = temp;
        return;
    }
    list_pointer curr = *ptr;
    while (curr->link != NULL) curr = curr->link;
    curr->link = temp;
}

void insert_after(list_pointer ptr, int key, int data) {
    while (ptr != NULL && ptr->data != key) ptr = ptr->link;
    if (ptr == NULL) {
        printf("Key %d not found!\n", key);
        return;
    }
    list_pointer temp = create_node(data);
    temp->link = ptr->link;
    ptr->link = temp;
}

void delete_key(list_pointer *ptr, int key) {
    list_pointer curr = *ptr, trail = NULL;
    while (curr != NULL && curr->data != key) {
        trail = curr;
        curr = curr->link;
    }
    if (curr == NULL) {
        printf("Key %d not found!\n", key);
        return;
    }
    if (trail == NULL) *ptr = curr->link;
    else trail->link = curr->link;
    free(curr);
    printf("Deleted %d\n", key);
}

void search_list(list_pointer ptr, int key) {
    int pos = 1;
    while (ptr != NULL) {
        if (ptr->data == key) {
            printf("Key %d found at position %d\n", key, pos);
            return;
        }
        ptr = ptr->link;
        pos++;
    }
    printf("Key %d not found\n", key);
}

void display_and_length(list_pointer ptr) {
    int len = 0;
    printf("Chain: ");
    while (ptr != NULL) {
        printf("%d -> ", ptr->data);
        ptr = ptr->link;
        len++;
    }
    printf("NULL (Length = %d)\n", len);
}

list_pointer invert(list_pointer lead) {
    list_pointer middle = NULL, trail;
    while (lead != NULL) {
        trail = middle;
        middle = lead;
        lead = lead->link;
        middle->link = trail;
    }
    return middle;
}

list_pointer concatenate(list_pointer ptr1, list_pointer ptr2) {
    if (ptr1 == NULL) return ptr2;
    if (ptr2 == NULL) return ptr1;
    list_pointer temp = ptr1;
    while (temp->link != NULL) temp = temp->link;
    temp->link = ptr2;
    return ptr1;
}

void check_palindrome() {
    char word[100];
    printf("Enter a word: ");
    scanf("%s", word);

    cpointer stack = NULL, q_front = NULL, q_rear = NULL;

    for (int i = 0; word[i] != '\0'; i++) {
        cpointer snode = malloc(sizeof(cnode));
        snode->ch = word[i];
        snode->link = stack;
        stack = snode;

        cpointer qnode = malloc(sizeof(cnode));
        qnode->ch = word[i];
        qnode->link = NULL;
        if (q_rear == NULL) q_front = q_rear = qnode;
        else {
            q_rear->link = qnode;
            q_rear = qnode;
        }
    }

    int is_pal = 1;
    while (stack != NULL && q_front != NULL) {
        if (stack->ch != q_front->ch) is_pal = 0;
        cpointer stmp = stack;
        stack = stack->link;
        free(stmp);

        cpointer qtmp = q_front;
        q_front = q_front->link;
        free(qtmp);
    }

    if (is_pal) printf("'%s' IS a palindrome.\n", word);
    else printf("'%s' is NOT a palindrome.\n", word);
}

int main() {
    list_pointer head = NULL, head2 = NULL;
    int choice, val, key, n2;

    while (1) {
        printf("\n1. Insert Front\n2. Insert End\n3. Insert After Key\n4. Delete by Key\n");
        printf("5. Search\n6. Display & Length\n7. Invert\n8. Concatenate Second List\n");
        printf("9. Palindrome Check\n10. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                insert_front(&head, val);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &val);
                insert_end(&head, val);
                break;
            case 3:
                printf("Enter key and value: ");
                scanf("%d %d", &key, &val);
                insert_after(head, key, val);
                break;
            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                delete_key(&head, key);
                break;
            case 5:
                printf("Enter key to search: ");
                scanf("%d", &key);
                search_list(head, key);
                break;
            case 6:
                display_and_length(head);
                break;
            case 7:
                head = invert(head);
                printf("Chain inverted.\n");
                break;
            case 8:
                head2 = NULL;
                printf("Enter count of elements in second list: ");
                scanf("%d", &n2);
                for (int i = 0; i < n2; i++) {
                    scanf("%d", &val);
                    insert_end(&head2, val);
                }
                head = concatenate(head, head2);
                printf("Lists concatenated.\n");
                break;
            case 9:
                check_palindrome();
                break;
            case 10:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
