#include <ctype.h>
#include <stdio.h>
#include <string.h>
#define MAX_BOOKS 100
struct Date {
  int month;
  int year;
};
struct Book {
  char isbn[20];
  char title[100];
  char author[100];
  int quantity;
  float price;
  struct Date pubDate;
};
struct Book books[MAX_BOOKS];
int bookCount = 0;
int findBook(char isbn[]) {
  for (int i = 0; i < bookCount; i++) {
    if (strcmp(books[i].isbn, isbn) == 0) {
      return i;
    }
  }
  return -1;
}
int isValidISBN(char isbn[]) {
  if (strlen(isbn) != 13)
    return 0;
  for (int i = 0; i < 13; i++) {
    if (!isdigit(isbn[i]))
      return 0;
  }
  return 1;
}
int isValidDate(int month, int year) {
  return (month >= 1 && month <= 12 && year > 0);
}
void printOneBook(struct Book b) {
  char *months[] = {"",        "January",  "February", "March",  "April",
                    "May",     "June",     "July",     "August", "September",
                    "October", "November", "December"};
  printf("ISBN: %s\n", b.isbn);
  printf("Title: %s\n", b.title);
  printf("Author: %s\n", b.author);
  printf("Quantity: %d\n", b.quantity);
  printf("Price: %.2f$\n", b.price);
  printf("Published: %s %d\n", months[b.pubDate.month], b.pubDate.year);
}
void loadBooks() {
  FILE *fp = fopen("books.txt", "r");
  if (fp == NULL) {
    printf("Could not open books.txt\n");
    return;
  }
  bookCount = 0;
  while (bookCount < MAX_BOOKS &&
         fscanf(fp, " %13[^,],%99[^,],%99[^,],%d,%f,%d-%d",
                books[bookCount].isbn, books[bookCount].title,
                books[bookCount].author, &books[bookCount].quantity,
                &books[bookCount].price, &books[bookCount].pubDate.month,
                &books[bookCount].pubDate.year) == 7) {
    bookCount++;
  }
  fclose(fp);
  printf("Loaded %d book(s).\n", bookCount);
}
void searchBook() {
  char isbn[20];
  printf("Enter ISBN: ");
  scanf("%19s", isbn);
  int idx = findBook(isbn);
  if (idx == -1) {
    printf("Book not found.\n");
    return;
  }
  printOneBook(books[idx]);
}
void addBook() {
  if (bookCount >= MAX_BOOKS) {
    printf("Library is full.\n");
    return;
  }
  struct Book b;
  printf("Enter ISBN (13 digits): ");
  scanf("%19s", b.isbn);
  if (!isValidISBN(b.isbn)) {
    printf("Error: ISBN must be 13 digits.\n");
    return;
  }
  if (findBook(b.isbn) != -1) {
    printf("Error: Duplicate ISBN.\n");
    return;
  }
  printf("Enter Title: ");
  scanf(" %99[^\n]", b.title);
  printf("Enter Author: ");
  scanf(" %99[^\n]", b.author);
  printf("Enter Quantity: ");
  scanf("%d", &b.quantity);
  printf("Enter Price: ");
  scanf("%f", &b.price);
  printf("Enter Publication Date (month year): ");
  scanf("%d %d", &b.pubDate.month, &b.pubDate.year);
  if (!isValidDate(b.pubDate.month, b.pubDate.year)) {
    printf("Error: Invalid date.\n");
    return;
  }
  books[bookCount] = b;
  bookCount++;
  printf("Book added.\n");
}
void deleteBook() {
  char isbn[20];
  printf("Enter ISBN to delete: ");
  scanf("%19s", isbn);
  int idx = findBook(isbn);
  if (idx == -1) {
    printf("Error: Book not found\n");
    return;
  }
  for (int i = idx; i < bookCount - 1; i++) {
    books[i] = books[i + 1];
  }
  bookCount--;
  printf("Book deleted.\n");
}
void sortByTitle() {
  for (int i = 0; i < bookCount - 1; i++) {
    for (int j = 0; j < bookCount - i - 1; j++) {
      if (strcmp(books[j].title, books[j + 1].title) > 0) {
        struct Book temp = books[j];
        books[j] = books[j + 1];
        books[j + 1] = temp;
      }
    }
  }
}
void printBooks() {
  if (bookCount == 0) {
    printf("No books found.\n");
    return;
  }

  sortByTitle();
  for (int i = 0; i < bookCount; i++) {
    printf("\n");
    printOneBook(books[i]);
  }
}
void saveBooks() {
  FILE *fp = fopen("books.txt", "w");
  if (fp == NULL) {
    printf("Error saving file.\n");
    return;
  }
  for (int i = 0; i < bookCount; i++) {
    fprintf(fp, "%s,%s,%s,%d,%.2f,%d-%d\n", books[i].isbn, books[i].title,
            books[i].author, books[i].quantity, books[i].price,
            books[i].pubDate.month, books[i].pubDate.year);
  }
  fclose(fp);
  printf("Saved %d book(s).\n", bookCount);
}
void modifyBook() {
  char isbn[20];
  printf("Enter ISBN to modify: ");
  scanf("%19s", isbn);
  int idx = findBook(isbn);
  if (idx == -1) {
    printf("Error: Book not found\n");
    return;
  }
  struct Book b;
  printf("Enter new ISBN (13 digits): ");
  scanf("%19s", b.isbn);
  if (!isValidISBN(b.isbn)) {
    printf("Error: ISBN must be 13 digits.\n");
    return;
  }
  int dup = findBook(b.isbn);
  if (dup != -1 && dup != idx) {
    printf("Error: Duplicate ISBN.\n");
    return;
  }
  printf("Enter new Title: ");
  scanf(" %99[^\n]", b.title);
  printf("Enter new Author: ");
  scanf(" %99[^\n]", b.author);
  printf("Enter new Quantity: ");
  scanf("%d", &b.quantity);
  printf("Enter new Price: ");
  scanf("%f", &b.price);
  printf("Enter new Publication Date (month year): ");
  scanf("%d %d", &b.pubDate.month, &b.pubDate.year);
  if (!isValidDate(b.pubDate.month, b.pubDate.year)) {
    printf("Error: Invalid date.\n");
    return;
  }
  books[idx] = b;
  printf("Book modified.\n");
}
int main() {
  char cmd[20];
  loadBooks();
  while (1) {
    printf("\nMenu: ADD | DELETE | SEARCH | PRINT | SAVE | MODIFY | QUIT\n");
    printf("Command: ");
    scanf("%19s", cmd);
    if (strcmp(cmd, "ADD") == 0) {
      addBook();
    } else if (strcmp(cmd, "DELETE") == 0) {
      deleteBook();
    } else if (strcmp(cmd, "SEARCH") == 0) {
      searchBook();
    } else if (strcmp(cmd, "PRINT") == 0) {
      printBooks();
    } else if (strcmp(cmd, "SAVE") == 0) {
      saveBooks();
    } else if (strcmp(cmd, "MODIFY") == 0) {
      modifyBook();
    } else if (strcmp(cmd, "QUIT") == 0) {
      printf("Warning: All unsaved changes will be discarded.\n");
      break;
    } else {
      printf("Error: Invalid command\n");
    }
  }
  return 0;
}
