#include <stdio.h>
#include <stdlib.h>
#include<string.h>

struct Order {
    int orderId;
    char customerName[50];
    char foodItem[50];
    int quantity;
    int priority;
    int status;

    struct Order *next;
};

struct Order* addOrder(struct Order *head) {

    struct Order *newNode = malloc(sizeof(struct Order));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return head;
    }

    printf("Enter Order ID: ");
    scanf("%d", &newNode->orderId);

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", newNode->customerName);

    printf("Enter Food Item: ");
    scanf(" %49[^\n]", newNode->foodItem);

    printf("Enter Quantity: ");
    scanf("%d", &newNode->quantity);

    printf("Enter Priority (1-Normal, 2-High, 3-Express): ");
    scanf("%d", &newNode->priority);

    newNode->status = 0;
    newNode->next = NULL;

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

        temp = temp->next;
    }

    printf("----------------------\n");
}

int main() {

    struct Order *head = NULL;
    int choice;

    do {
        printf("\n===== FOOD DELIVERY SYSTEM =====\n");
        printf("1. Add Order\n");
        printf("2. Display Orders\n");
        printf("3. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            head = addOrder(head);
        }
        else if (choice == 2) {
            displayOrders(head);
        }
        else if (choice == 3) {
            printf("Exiting program...\n");
        }
        else {
            printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}