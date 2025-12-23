#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_SIZE 4

// Contact structure
typedef struct {
    char *name;
    char *phone;
    char *email;
} Contact;

// Contact book - pointer to pointer for dynamic resizing
typedef struct {
    Contact **list;    // pointer to pointer to Contact
    int size;          // current count
    int max;           // current capacity
} Book;

Book* create_book() {
    Book *book = malloc(sizeof(Book));
    book->list = malloc(START_SIZE * sizeof(Contact*));
    book->size = 0;
    book->max = START_SIZE;
    return book;
}

// Pointer to pointer resizing - key concept!
void grow(Book *book) {
    if (book->size < book->max) return;

    book->max *= 2;
    Contact *new_list = realloc(book->list, book->max * sizeof(Contact));
    book->list = new_list;
}

// Add using pointers heavily
void add(Book *book, char *n, char *p, char *e) {
    grow(book);

    Contact *c = malloc(sizeof(Contact));
    c->name = strdup(n);
    c->phone = strdup(p);
    c->email = strdup(e);

    book->list[book->size] = c;  // pointer assignment
    book->size++;
    printf("➕ Added: %s\n", n);
}

// Search using pointer traversal
Contact* find(Book *book, char *name) {
    for (int i = 0; i < book->size; i++) {
        if (strcmp(book->list[i]->name, name) == 0) {
            return book->list[i];  // return struct pointer
        }
    }
    return NULL;
}

// Delete using pointer swap
void remove_contact(Book *book, char *name) {
    for (int i = 0; i < book->size; i++) {
        if (strcmp(book->list[i]->name, name) == 0) {
            // Swap pointers with last
            book->list[i] = book->list[book->size - 1];
            book->size--;
            printf("🗑 Removed: %s\n", name);
            return;
        }
    }
    printf("❌ Not found: %s\n", name);
}

// Print using pointer dereferencing
void show(Book *book) {
    printf("\n📱 Contacts (%d):\n", book->size);
    for (int i = 0; i < book->size; i++) {
        Contact *c = book->list[i];
        printf("%d. %s → %s → %s\n", i+1, c->name, c->phone, c->email);
    }
}

// Cleanup all pointers
void destroy(Book *book) {
    for (int i = 0; i < book->size; i++) {
        free(book->list[i]->name);
        free(book->list[i]->phone);
        free(book->list[i]->email);
        free(book->list[i]);
    }
    free(book->list);
    free(book);
}

int main() {
    Book *book = create_book();
    char input[100];

    while (1) {
        printf("\n[1]Add [2]Find [3]Del [4]List [0]Quit: ");
        fgets(input, 100, stdin);
        int choice = input[0] - '0';

        if (choice == 0) break;

        switch (choice) {
            case 1:
                printf("Name: "); fgets(input, 100, stdin); input[strcspn(input,"\n")]=0;
                char name[50], phone[20], email[30];
                strcpy(name, input);
                printf("Phone: "); fgets(phone, 20, stdin); phone[strcspn(phone,"\n")]=0;
                printf("Email: "); fgets(email, 30, stdin); email[strcspn(email,"\n")]=0;
                add(book, name, phone, email);
                break;

            case 2:
                printf("Name: "); fgets(input, 100, stdin); input[strcspn(input,"\n")]=0;
                Contact *found = find(book, input);
                if (found) printf("✅ %s: %s | %s\n", found->name, found->phone, found->email);
                else printf("❌ Not found\n");
                break;

            case 3:
                printf("Name: "); fgets(input, 100, stdin); input[strcspn(input,"\n")]=0;
                remove_contact(book, input);
                break;

            case 4: show(book); break;
        }
    }

    destroy(book);
    return 0;
}
