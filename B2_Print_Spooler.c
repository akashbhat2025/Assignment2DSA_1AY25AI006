#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int job_id;
    char name[50];
} Job;

Job *queue;
int front = 0, rear = 0, capacity = 4;

int is_full() {
    return (rear + 1) % capacity == front;
}

int is_empty() {
    return front == rear;
}

void resize() {
    int new_cap = capacity * 2;
    Job *new_q = malloc(new_cap * sizeof(Job));
    if (!new_q) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    int count = 0;
    int i = (front + 1) % capacity;
    while (i != (rear + 1) % capacity) {
        new_q[++count] = queue[i];
        i = (i + 1) % capacity;
    }

    free(queue);
    queue = new_q;
    front = 0;
    rear = count;
    capacity = new_cap;
    printf("Queue resized! New capacity = %d\n", capacity);
}

void add_job(int id, char *name) {
    if (is_full()) {
        resize();
    }
    rear = (rear + 1) % capacity;
    queue[rear].job_id = id;
    strcpy(queue[rear].name, name);
    printf("Added Job [%d: %s]\n", id, name);
}

void process_job() {
    if (is_empty()) {
        printf("Queue is empty! No jobs to process.\n");
        return;
    }
    front = (front + 1) % capacity;
    printf("Processed Job [%d: %s]\n", queue[front].job_id, queue[front].name);
}

void display_queue() {
    if (is_empty()) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Current Queue: ");
    int i = (front + 1) % capacity;
    while (i != (rear + 1) % capacity) {
        printf("[%d: %s] ", queue[i].job_id, queue[i].name);
        i = (i + 1) % capacity;
    }
    printf("\n");
}

int main() {
    int choice, id;
    char name[50];
    queue = malloc(capacity * sizeof(Job));

    while (1) {
        printf("\n1. Add Job\n2. Process Job\n3. Display Queue\n4. Show Front, Rear & Capacity\n5. Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Job ID and Name: ");
                scanf("%d %s", &id, name);
                add_job(id, name);
                break;
            case 2:
                process_job();
                break;
            case 3:
                display_queue();
                break;
            case 4:
                printf("Front = %d, Rear = %d, Capacity = %d\n", front, rear, capacity);
                break;
            case 5:
                free(queue);
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
