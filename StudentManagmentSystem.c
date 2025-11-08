#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Student {
    int rollno;
    char name[50];
    float Marks;
    struct Student *next;
};

void addStudent(struct Student **head_ref) {
    struct Student *newStudent = (struct Student *)malloc(sizeof(struct Student));

    printf("Enter Student Name : \n ");
    scanf("%s", newStudent->name);

    printf("Enter Student Roll No  : \n ");
    scanf("%d", &newStudent->rollno);

    printf("Enter Student Marks  : \n ");
    scanf("%f", &newStudent->Marks);

    newStudent->next = NULL;

    if (*head_ref == NULL) {
        *head_ref = newStudent;
        printf("New Student Added Successfully\n");
        return;
    }

    struct Student *temp = *head_ref;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newStudent;
    printf("New Student Added Successfully\n");
    return;
}

void displayStudent(struct Student *head) {
    if (head == NULL) {
        printf("No student Found\n");
        return;
    } else {
        printf("\nList of Students : \n");

        struct Student *temp = head;

        while (temp != NULL) {
            printf("\nStudent Name : %s\n", temp->name);
            printf("Student Roll Number : %d\n", temp->rollno);
            printf("Student Marks : %.2f\n", temp->Marks);
            temp = temp->next;
        }
    }
}

void searchStudent(struct Student *head, int roll) {
    struct Student *temp = head;
    while (temp != NULL) {
        if (temp->rollno == roll) {
            printf("\nStudent Found!\n");
            printf("Roll No: %d \nName: %s \nMarks: %.2f\n",
                   temp->rollno, temp->name, temp->Marks);
            return;
        }
        temp = temp->next;
    }
    printf("\nStudent not found\n");
}

void updateStudent(struct Student *head, int roll) {
    struct Student *temp = head;
    while (temp != NULL) {
        if (temp->rollno == roll) {
            printf("\nEnter new name: ");
            scanf("%s", temp->name);
            printf("Enter new marks: ");
            scanf("%f", &temp->Marks);
            printf("\nStudent details updated successfully\n");
            return;
        }
        temp = temp->next;
    }
    printf("\nStudent not found\n");
}

void deleteStudent(struct Student **head_ref, int roll) {
    struct Student *temp = *head_ref, *prev = NULL;

    if (temp == NULL) {
        printf("\nList is empty!\n");
        return;
    }

    if (temp != NULL && temp->rollno == roll) {
        *head_ref = temp->next;
        free(temp);
        printf("\nStudent deleted successfully!\n");
        return;
    }

    while (temp != NULL && temp->rollno != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nStudent not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("\nStudent deleted successfully\n");
}

int main() {
    struct Student *head = NULL;
    int choice, roll;

    while (1) {
        printf("\n===== STUDENT MANAGEMENT MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent(&head);
                break;
            case 2:
                displayStudent(head);
                break;
            case 3:
                printf("\nEnter Roll Number to Search: ");
                scanf("%d", &roll);
                searchStudent(head, roll);
                break;
            case 4:
                printf("\nEnter Roll Number to Update: ");
                scanf("%d", &roll);
                updateStudent(head, roll);
                break;
            case 5:
                printf("\nEnter Roll Number to Delete: ");
                scanf("%d", &roll);
                deleteStudent(&head, roll);
                break;
            case 6:
                printf("\nExiting... Bye 👋\n");
                exit(0);
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
