#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    char author[100];
    int quantity;
    int available;
};

void addBook();
void displayBooks();
void searchBook();
void deleteBook();
void issueBook();
void returnBook();
void adminPanel();
void studentPanel();

void clear() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
void pause() {
    printf("\nPress Enter to continue...");
    getchar(); getchar();
}

int main(void) {
    int choice;

    while (1) {
        clear();
        printf("==========================================\n");
        printf("       LIBRARY MANAGEMENT SYSTEM          \n");
        printf("==========================================\n");
        printf("1. Admin Login\n");
        printf("2. Student Panel\n");
        printf("3. Exit\n");
        printf("==========================================\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1: adminPanel(); break;
            case 2: studentPanel(); break;
            case 3: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

void adminPanel() {
    char username[20], password[20];
    int choice;

    printf("\n--- Admin Login ---\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        printf("Login successful!\n");

        while (1) {
            printf("\n--- Admin Panel ---\n");
            printf("1. Add Book\n");
            printf("2. Display Books\n");
            printf("3. Search Book\n");
            printf("4. Delete Book\n");
            printf("5. Logout\n");
            printf("Enter choice: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1: addBook(); break;
                case 2: displayBooks(); break;
                case 3: searchBook(); break;
                case 4: deleteBook(); break;
                case 5: return;
                default: printf("Invalid choice!\n");
            }
        }
    } else {
        printf("Invalid credentials!\n");
        pause();
    }
}

void studentPanel() {
    int choice;

    while (1) {
        printf("\n--- Student Panel ---\n");
        printf("1. View Books\n");
        printf("2. Search Book\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayBooks(); break;
            case 2: searchBook(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: return;
            default: printf("Invalid choice!\n"); pause();
        }
    }
}

void addBook() {
    struct Book b;
    FILE *fp = fopen("books.txt", "a");
    clear();
    printf("---------- ADD NEW RECORD ----------\n");
    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    printf("Enter Title (use_underscore): ");
    scanf("%s", b.title);
    printf("Enter Author (use_underscore): ");
    scanf("%s", b.author);
    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    b.available = b.quantity;

    fprintf(fp, "%d %s %s %d %d\n",
            b.id, b.title, b.author, b.quantity, b.available);

    fclose(fp);

    printf("Book added successfully!\n");
    pause();
}

void displayBooks() {
    struct Book b;
    FILE *fp = fopen("books.txt", "r");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n%-5s %-20s %-15s %-5s %-10s\n", "ID", "Title", "Author", "Qty", "Available");
    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%d %s %s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) != EOF) {

        printf("%-5d %-20s %-15s %-5d %-10d\n", b.id, b.title, b.author, b.quantity, b.available);
    }

    fclose(fp);
}

void searchBook() {
    struct Book b;
    int id, found = 0;

    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    FILE *fp = fopen("books.txt", "r");

    while (fscanf(fp, "%d %s %s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) != EOF) {

        if (b.id == id) {
           printf("\n MATCH FOUND \n");
            printf("Title:     %s\n", b.title);
            printf("Author:    %s\n", b.author);
            printf("In Stock:  %d\n", b.available);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");

    fclose(fp);
}

void deleteBook() {
    struct Book b;
    int id, found = 0;

    printf("\nEnter Book ID to delete: ");
    scanf("%d", &id);

    FILE *fp = fopen("books.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    while (fscanf(fp, "%d %s %s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) != EOF) {

        if (b.id != id) {
            fprintf(temp, "%d %s %s %d %d\n",
                    b.id, b.title, b.author,
                    b.quantity, b.available);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found){
        printf("Book deleted successfully!\n");
    }
    else{
        printf("Book not found!\n");
    }
    pause();
}

void issueBook() {
    struct Book b;
    int id, issueDate;
    char student[50];
    int found = 0;

    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    FILE *fp = fopen("books.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    while (fscanf(fp, "%d %s %s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) != EOF) {

        if (b.id == id && b.available > 0) {
            printf("Enter Student Name: ");
            scanf("%s", student);
            printf("Enter Issue Date (DD): ");
            scanf("%d", &issueDate);

            b.available--;
            found = 1;

            FILE *issueFile = fopen("issue.txt", "a");
            fprintf(issueFile, "%d %s %d\n", id, student, issueDate);
            fclose(issueFile);

            printf("Book issued successfully!\n");
        }

        fprintf(temp, "%d %s %s %d %d\n",
                b.id, b.title, b.author,
                b.quantity, b.available);
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found)
        printf("Book not available or not found!\n");
}

void returnBook() {
    int id, returnDate, issueDate, found = 0;
    char student[50];

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    FILE *issueFile = fopen("issue.txt", "r");
    FILE *tempIssue = fopen("tempIssue.txt", "w");

    while (fscanf(issueFile, "%d %s %d",
                  &id, student, &issueDate) != EOF) {

        printf("Enter Return Date (DD): ");
        scanf("%d", &returnDate);

        int lateDays = returnDate - issueDate - 7;
        if (lateDays > 0)
            printf("Fine: Rs.%d\n", lateDays * 5);
        else
            printf("No fine.\n");

        found = 1;
        break;
    }

    fclose(issueFile);
    fclose(tempIssue);

    if (!found)
        printf("Issue record not found!\n");

    FILE *fp = fopen("books.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Book b;

    while (fscanf(fp, "%d %s %s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) != EOF) {

        if (b.id == id)
            b.available++;

        fprintf(temp, "%d %s %s %d %d\n",
                b.id, b.title, b.author,
                b.quantity, b.available);
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    printf("Book returned successfully!\n");
    pause();
}
