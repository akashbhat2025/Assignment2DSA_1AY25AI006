#include <stdio.h>
#include <stdlib.h>

typedef struct node *node_pointer;
typedef struct node {
    node_pointer llink;
    int data;
    node_pointer rlink;
} node;

node_pointer create_node(int data) {
    node_pointer temp = malloc(sizeof(node));
    temp->data = data;
    temp->llink = temp->rlink = NULL;
    return temp;
}

void dinsert(node_pointer prev, node_pointer newnode) {
    newnode->llink = prev;
    newnode->rlink = prev->rlink;
    prev->rlink->llink = newnode;
    prev->rlink = newnode;
}

void ddelete(node_pointer head, node_pointer deleted) {
    if (head == deleted) {
        printf("Deletion of head node is not permitted!\n");
        return;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    printf("Deleted %d\n", deleted->data);
    free(deleted);
}

node_pointer find_node(node_pointer head, int key) {
    node_pointer curr = head->rlink;
    while (curr != head) {
        if (curr->data == key) return curr;
        curr = curr->rlink;
    }
    return NULL;
}

void display_forward(node_pointer head) {
    if (head->rlink == head) {
        printf("Forward : List is empty\n");
        return;
    }
    printf("Forward : HEAD <-> ");
    node_pointer curr = head->rlink;
    while (curr != head) {
        printf("%d <-> ", curr->data);
        curr = curr->rlink;
    }
    printf("HEAD\n");
}

void display_backward(node_pointer head) {
    if (head->llink == head) {
        printf("Backward: List is empty\n");
        return;
    }
    printf("Backward: HEAD <-> ");
    node_pointer curr = head->llink;
    while (curr != head) {
        printf("%d <-> ", curr->data);
        curr = curr->llink;
    }
    printf("HEAD\n");
}

void verify(node_pointer head) {
    node_pointer ptr = head;
    do {
        if (ptr != ptr->llink->rlink || ptr != ptr->rlink->llink) {
            printf("Verification FAILED at node %d!\n", ptr->data);
            return;
        }
        ptr = ptr->rlink;
    } while (ptr != head);
    printf("Verification PASSED: ptr == ptr->llink->rlink == ptr->rlink->llink for all nodes.\n");
}

int main() {
    node_pointer head = create_node(-1);
    head->llink = head->rlink = head;

    printf("--- Initial Empty List ---\n");
    display_forward(head);
    verify(head);

    printf("\n--- Inserting 10, 20, 30 ---\n");
    dinsert(head->llink, create_node(10));
    dinsert(head->llink, create_node(20));
    dinsert(head->llink, create_node(30));
    display_forward(head);
    display_backward(head);
    verify(head);

    printf("\n--- Inserting 25 after 20 ---\n");
    node_pointer n20 = find_node(head, 20);
    if (n20) dinsert(n20, create_node(25));
    display_forward(head);
    display_backward(head);
    verify(head);

    printf("\n--- Deleting 20 ---\n");
    n20 = find_node(head, 20);
    if (n20) ddelete(head, n20);
    display_forward(head);
    display_backward(head);
    verify(head);

    printf("\n--- Attempting to Delete Head Node ---\n");
    ddelete(head, head);
    verify(head);

    printf("\n--- Deleting All Remaining Nodes ---\n");
    while (head->rlink != head) {
        ddelete(head, head->rlink);
    }
    display_forward(head);
    display_backward(head);
    verify(head);

    free(head);
    return 0;
}
