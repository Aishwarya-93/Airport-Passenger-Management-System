#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50   
#define NAME_LEN 50

struct Passenger {
    int id;
    char name[NAME_LEN];
    char destination[NAME_LEN];
};

struct Queue {
    int front, rear;
    struct Passenger passengers[MAX];
};

struct Stack {
    int top;
    struct Passenger boardingPass[MAX];
};

void initQueue(struct Queue *q);
int isQueueEmpty(struct Queue *q);
int isQueueFull(struct Queue *q);
void enqueue(struct Queue *q, struct Passenger p);
struct Passenger dequeue(struct Queue *q);

void initStack(struct Stack *s);
int isStackEmpty(struct Stack *s);
int isStackFull(struct Stack *s);
void push(struct Stack *s, struct Passenger p);
struct Passenger pop(struct Stack *s);

void issueBoardingPass(struct Queue *q, struct Stack *s);
void undoLastPass(struct Stack *s);
void displayQueue(struct Queue *q);
void displayBoarded(struct Stack *s);

int main() {
    struct Queue waitingQueue;
    struct Stack boardingStack;
    struct Passenger p;
    int choice;

    initQueue(&waitingQueue);
    initStack(&boardingStack);

    do {
        printf("\n=== AIRPORT CHECK-IN SYSTEM ===\n");
        printf("1. Add Passenger to Queue\n");
        printf("2. Issue Boarding Pass\n");
        printf("3. Undo Last Issued Pass\n");
        printf("4. Display Waiting Queue\n");
        printf("5. Display Boarded Passengers\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                if (isQueueFull(&waitingQueue)) {
                    printf("Queue full! Cannot add more passengers.\n");
                } else {
                    printf("Enter Passenger ID: ");
                    scanf("%d", &p.id);
                    getchar();
                    printf("Enter Name: ");
                    fgets(p.name, NAME_LEN, stdin);
                    p.name[strcspn(p.name, "\n")] = '\0';
                    printf("Enter Destination: ");
                    fgets(p.destination, NAME_LEN, stdin);
                    p.destination[strcspn(p.destination, "\n")] = '\0';
                    enqueue(&waitingQueue, p);
                }
                break;

            case 2:
                issueBoardingPass(&waitingQueue, &boardingStack);
                break;

            case 3:
                undoLastPass(&boardingStack);
                break;

            case 4:
                displayQueue(&waitingQueue);
                break;

            case 5:
                displayBoarded(&boardingStack);
                break;

            case 0:
                printf("Exiting system... ✈️\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

void initQueue(struct Queue *q) {
    q->front = q->rear = -1;
}

int isQueueEmpty(struct Queue *q) {
    return q->front == -1;
}

int isQueueFull(struct Queue *q) {
    return q->rear == MAX - 1;
}

void enqueue(struct Queue *q, struct Passenger p) {
    if (isQueueFull(q)) return;

    if (q->front == -1)
        q->front = 0;
    q->rear++;
    q->passengers[q->rear] = p;

    printf("Passenger %s added to queue.\n", p.name);
}

struct Passenger dequeue(struct Queue *q) {
    struct Passenger p;
    if (isQueueEmpty(q)) {
        p.id = -1;
        return p;
    }

    p = q->passengers[q->front];
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
    return p;
}

void initStack(struct Stack *s) {
    s->top = -1;
}

int isStackEmpty(struct Stack *s) {
    return s->top == -1;
}

int isStackFull(struct Stack *s) {
    return s->top == MAX - 1;
}

void push(struct Stack *s, struct Passenger p) {
    if (isStackFull(s)) {
        printf("Boarding pass stack full!\n");
        return;
    }
    s->boardingPass[++s->top] = p;
    printf("Boarding pass issued for %s.\n", p.name);
}

struct Passenger pop(struct Stack *s) {
    struct Passenger p;
    if (isStackEmpty(s)) {
        p.id = -1;
        return p;
    }
    p = s->boardingPass[s->top--];
    return p;
}

void issueBoardingPass(struct Queue *q, struct Stack *s) {
    if (isQueueEmpty(q)) {
        printf("No passengers in queue.\n");
        return;
    }
    struct Passenger p = dequeue(q);
    push(s, p);
}

void undoLastPass(struct Stack *s) {
    if (isStackEmpty(s)) {
        printf("No boarding passes to undo.\n");
        return;
    }
    struct Passenger p = pop(s);
    printf("Undo successful! Boarding pass for %s canceled.\n", p.name);
}

void displayQueue(struct Queue *q) {
    if (isQueueEmpty(q)) {
        printf("No passengers in queue.\n");
        return;
    }
    printf("\n-- Waiting Queue --\n");
    for (int i = q->front; i <= q->rear; i++) {
        printf("ID: %d | Name: %s | Destination: %s\n",
               q->passengers[i].id, q->passengers[i].name, q->passengers[i].destination);
    }
}

void displayBoarded(struct Stack *s) {
    if (isStackEmpty(s)) {
        printf("No passengers have boarded yet.\n");
        return;
    }
    printf("\n-- Boarded Passengers (Latest First) --\n");
    for (int i = s->top; i >= 0; i--) {
        printf("ID: %d | Name: %s | Destination: %s\n",
               s->boardingPass[i].id, s->boardingPass[i].name, s->boardingPass[i].destination);
    }
}
