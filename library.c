#include <stdio.h>
#define MAX 100

typedef struct {
    int id;
    char title[60];
    int issued;
} Book;

Book books[MAX];
int count = 0;

/* Find the array index of a book by ID. */
int findBook(int id) {
    for (int i = 0; i < count; i++)
        if (books[i].id == id) return i;
    return -1;
}

void addBook(void) {
    Book b;
    if (count == MAX) {
        printf("Library is full.\n");
        return;
    }
    printf("Enter book ID: ");
    if (scanf("%d", &b.id) != 1) return;
    if (b.id <= 0 || findBook(b.id) != -1) {
        printf("Invalid or duplicate ID.\n");
        return;
    }
    printf("Enter book title (one word): ");
    if (scanf("%59s", b.title) != 1) return;
    b.issued = 0;
    books[count++] = b;
    printf("Book added.\n");
}

void showBook(int i) {
    printf("%d  %s  %s\n", books[i].id, books[i].title,
           books[i].issued ? "Issued" : "Available");
}

void displayBooks(void) {
    if (count == 0) printf("No books found.\n");
    for (int i = 0; i < count; i++) showBook(i);
}

void searchBook(void) {
    int id, i;
    printf("Enter book ID: ");
    if (scanf("%d", &id) != 1) return;
    i = findBook(id);
    if (i == -1) printf("Book not found.\n");
    else showBook(i);
}

void changeStatus(int issue) {
    int id, i;
    printf("Enter book ID: ");
    if (scanf("%d", &id) != 1) return;
    i = findBook(id);
    if (i == -1) printf("Book not found.\n");
    else if (books[i].issued == issue)
        printf("Already in that state.\n");
    else {
        books[i].issued = issue;
        printf(issue ? "Book issued.\n" : "Book returned.\n");
    }
}

int main(void) {
    int choice;
    do {
        printf("\n1.Add 2.Display 3.Search 4.Issue 5.Return 6.Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: changeStatus(1); break;
            case 5: changeStatus(0); break;
            case 6: printf("Thank you.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
    return 0;
}
