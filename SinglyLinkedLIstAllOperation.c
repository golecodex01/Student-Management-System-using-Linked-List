#include<stdio.h>
#include<stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void insertFirst(struct Node **head_ref, int newData) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = newData;
    newNode->next = *head_ref;
    *head_ref = newNode;
}

void insertLast(struct Node **head_ref, int newData) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = newData;
    newNode->next = NULL;
    if (*head_ref == NULL) {
        *head_ref = newNode;
        return;
    }
    struct Node *temp = *head_ref;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}

void deleteFirst(struct Node **head_ref) {
    if (*head_ref == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node *temp = *head_ref;
    *head_ref = (*head_ref)->next;
    free(temp);
    printf("First node deleted\n");
}

void deleteLast(struct Node **head_ref) {
    if (*head_ref == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node *temp = *head_ref, *prev = NULL;
    if (temp->next == NULL) {
        free(temp);
        *head_ref = NULL;
        printf("Last node deleted\n");
        return;
    }
    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }
    prev->next = NULL;
    free(temp);
    printf("Last node deleted\n");
}

void traverseLinkedList(struct Node *head) {
    struct Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node *head = NULL;
    int choice, data;

    while (1) {
        printf("\n1. Insert at Beginning\n2. Insert at End\n3. Delete from Beginning\n4. Delete from End\n5. Display\n6. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                insertFirst(&head, data);
                break;
            case 2:
                printf("Enter data: ");
                scanf("%d", &data);
                insertLast(&head, data);
                break;
            case 3:
                deleteFirst(&head);
                break;
            case 4:
                deleteLast(&head);
                break;
            case 5:
                traverseLinkedList(head);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
}
