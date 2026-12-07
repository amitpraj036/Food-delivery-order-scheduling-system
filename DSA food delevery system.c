
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 100
#define MAX_AGENTS 5

struct Order {
    int orderId;
    char customerName[50];
    char foodItem[50];
    int quantity;
    int priority;
    int status;
    int agentId;

    struct Order *next;
};

// Priority Queue
struct Order *priorityQueue[MAX_ORDERS];
int pqSize = 0;

// Circular Queue
struct CircularQueue {
    int agents[MAX_AGENTS];
    int front;
    int rear;
    int count;
};

// ---------------- LINKED LIST ----------------

struct Order* addOrder(struct Order *head) {

    if (pqSize == MAX_ORDERS) {
        printf("Priority Queue is full!\n");
        return head;
    }

    struct Order *newNode = malloc(sizeof(struct Order));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return head;
    }

    printf("Enter Order ID: ");
    scanf("%d", &newNode->orderId);
    
    struct Order *temp = head;

while (temp != NULL) {

    if (temp->orderId == newNode->orderId && temp->status !=2) {

        printf("Error! Order ID already exists.\n");

        free(newNode);
        return head;
    }

    temp = temp->next;
}

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", newNode->customerName);

    printf("Enter Food Item: ");
    scanf(" %49[^\n]", newNode->foodItem);

    printf("Enter Quantity: ");
    scanf("%d", &newNode->quantity);

    printf("Enter Priority (1-Normal, 2-High, 3-Express): ");
    scanf("%d", &newNode->priority);

    if (newNode->priority < 1 || newNode->priority > 3) {
        printf("Invalid priority!\n");
        free(newNode);
        return head;
    }

    newNode->status = 0;
    newNode->agentId = 0;
    newNode->next = NULL;

    // Add to Linked List
    if (head == NULL) {
        head = newNode;
    }
    else {
        struct Order *temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    // Add to Priority Queue
    int i = pqSize - 1;

    while (i >= 0 &&
           priorityQueue[i]->priority < newNode->priority) {

        priorityQueue[i + 1] = priorityQueue[i];
        i--;
    }

    priorityQueue[i + 1] = newNode;
    pqSize++;

    printf("\nOrder added successfully!\n");

    return head;
}

void displayOrders(struct Order *head) {

    struct Order *temp = head;

    if (head == NULL) {
        printf("\nNo orders available.\n");
        return;
    }

    while (temp != NULL) {

        printf("\n----------------------\n");
        printf("Order ID: %d\n", temp->orderId);
        printf("Customer: %s\n", temp->customerName);
        printf("Food: %s\n", temp->foodItem);
        printf("Quantity: %d\n", temp->quantity);
        printf("Priority: %d\n", temp->priority);

        if (temp->status == 0)
            printf("Status: Pending\n");
        else if (temp->status == 1)
            printf("Status: Out for Delivery\n");
        else
            printf("Status: Delivered\n");

        if (temp->agentId != 0)
            printf("Agent ID: %d\n", temp->agentId);

        temp = temp->next;
    }

    printf("----------------------\n");
}

// ---------------- PRIORITY QUEUE ----------------

void displayPriorityQueue() {

    if (pqSize == 0) {
        printf("\nNo pending orders!\n");
        return;
    }

    printf("\n===== PRIORITY QUEUE =====\n");

    for (int i = 0; i < pqSize; i++) {

        printf("Order ID: %d | Customer: %s | Priority: %d\n",
               priorityQueue[i]->orderId,
               priorityQueue[i]->customerName,
               priorityQueue[i]->priority);
    }
}

// ---------------- CIRCULAR QUEUE ----------------

void initializeAgents(struct CircularQueue *q) {

    q->front = 0;
    q->rear = -1;
    q->count = 0;

    // Add 5 delivery agents
    for (int i = 1; i <= MAX_AGENTS; i++) {

        q->rear = (q->rear + 1) % MAX_AGENTS;
        q->agents[q->rear] = i;
        q->count++;
    }
}

void enqueueAgent(struct CircularQueue *q, int agentId) {

    if (q->count == MAX_AGENTS) {
        printf("Agent Queue is full!\n");
        return;
    }

    q->rear = (q->rear + 1) % MAX_AGENTS;

    q->agents[q->rear] = agentId;

    q->count++;
}

int dequeueAgent(struct CircularQueue *q) {

    if (q->count == 0) {
        return -1;
    }

    int agentId = q->agents[q->front];

    q->front = (q->front + 1) % MAX_AGENTS;

    q->count--;

    return agentId;
}

void displayAgents(struct CircularQueue *q) {

    if (q->count == 0) {
        printf("\nNo agents available!\n");
        return;
    }

    printf("\n===== AVAILABLE AGENTS =====\n");

    for (int i = 0; i < q->count; i++) {

        int index = (q->front + i) % MAX_AGENTS;

        printf("Agent %d\n", q->agents[index]);
    }
}

// ---------------- ASSIGN ORDER ----------------

void assignOrder(struct CircularQueue *q) {

    if (pqSize == 0) {
        printf("\nNo pending orders available!\n");
        return;
    }

    if (q->count == 0) {
        printf("\nNo delivery agents available!\n");
        return;
    }

    // Get highest priority order
    struct Order *order = priorityQueue[0];

    // Remove order from Priority Queue
    for (int i = 0; i < pqSize - 1; i++) {
        priorityQueue[i] = priorityQueue[i + 1];
    }

    pqSize--;

    // Get available agent
    int agentId = dequeueAgent(q);

    order->status = 1;
    order->agentId = agentId;

    printf("\nOrder Assigned Successfully!\n");
    printf("Order ID: %d\n", order->orderId);
    printf("Delivery Agent: %d\n", agentId);
}

// ---------------- COMPLETE DELIVERY ----------------

void completeDelivery(struct Order *head,
                      struct CircularQueue *q) {

    int id;

    printf("Enter Order ID: ");
    scanf("%d", &id);

    struct Order *temp = head;

    while (temp != NULL && temp->orderId != id) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Order not found!\n");
        return;
    }

    if (temp->status != 1) {
        printf("This order is not out for delivery!\n");
        return;
    }

    // Return agent to Circular Queue
    enqueueAgent(q, temp->agentId);

    temp->status = 2;

    printf("\nDelivery Completed Successfully!\n");
    printf("Order ID: %d\n", temp->orderId);
    printf("Agent %d is now available.\n", temp->agentId);

    temp->agentId = 0;
}

// ---------------- MAIN FUNCTION ----------------

int main() {

    struct Order *head = NULL;

    struct CircularQueue q;

    int choice;

    initializeAgents(&q);

    do {

        printf("\n===== FOOD DELIVERY SYSTEM =====\n");

        printf("1. Add Order\n");
        printf("2. Display All Orders\n");
        printf("3. Display Priority Queue\n");
        printf("4. Assign Order to Agent\n");
        printf("5. Complete Delivery\n");
        printf("6. Display Available Agents\n");
        printf("7. Exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                head = addOrder(head);
                break;

            case 2:
                displayOrders(head);
                break;

            case 3:
                displayPriorityQueue();
                break;

            case 4:
                assignOrder(&q);
                break;

            case 5:
                completeDelivery(head, &q);
                break;

            case 6:
                displayAgents(&q);
                break;

            case 7:
                printf("\nExiting program...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 7);

    // Free Linked List memory
    struct Order *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
