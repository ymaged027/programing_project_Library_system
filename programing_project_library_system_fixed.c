#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

/*===Book structure===*/
typedef struct {
  int month;
  int year;
} publication_date;

typedef struct {
  char isbn[14]; // 14 because 13 digits + '\0'
  char title[100];
  char author_name[100];
  int quantity;
  float price;
  publication_date pub_date;
} book;

/*===Global variables===*/
book b[MAX_BOOKS];
int count = 0; // number of books currently stored

const char *month_names[] = {"January",   "February", "March",    "April",
                             "May",       "June",     "July",     "August",
                             "September", "October",  "November", "December"};

/*===Load function===*/
void load(void) {
  FILE *f1;
  char line[500];
  book t;
  int fields;

  f1 = fopen("books.txt", "r");
  if (f1 == NULL) {
    printf(
        "Warning: couldn't open books.txt. Starting with an empty library.\n");
    return;
  }
  count = 0;
  // read one line at a time; stop at the end of the file or when the array is
  // full
  while (count < MAX_BOOKS && fgets(line, sizeof(line), f1) != NULL) {
    // %[^,] reads until the next comma; sscanf returns how many fields it
    // filled
    fields = sscanf(line, " %13[^,],%99[^,],%99[^,],%d,%f,%d-%d", t.isbn,
                    t.title, t.author_name, &t.quantity, &t.price,
                    &t.pub_date.month, &t.pub_date.year);
    if (fields == 7 && strlen(t.isbn) == 13 && t.pub_date.month >= 1 &&
        t.pub_date.month <= 12 && t.pub_date.year >= 1 &&
        t.pub_date.year <= 2026) {
      b[count] = t;
      count++;
    }
  }
  fclose(f1);
  printf("%d book(s) loaded.\n", count);
}

/*===Search function===*/
void search(void) {
  char isbn[100]; // bigger than 14 so a too-long ISBN is detected instead of
                  // being cut
  int i, found = 0;

  printf("Enter the ISBN number of the book you want to search: ");
  scanf("%99s", isbn);
  if (strlen(isbn) != 13) {
    printf("Error: ISBN must be exactly 13 digits.\n");
    return;
  }
  for (i = 0; i < 13; i++) {
    if (!isdigit((unsigned char)isbn[i])) {
      printf("Error: ISBN must contain digits only.\n");
      return;
    }
  }
  for (i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0) {
      printf("ISBN: %s\n", b[i].isbn);
      printf("Title: %s\n", b[i].title);
      printf("Author: %s\n", b[i].author_name);
      printf("Quantity: %d\n", b[i].quantity);
      printf("Price: %.2f$\n", b[i].price);
      printf("Published: %s %d\n", month_names[b[i].pub_date.month - 1],
             b[i].pub_date.year);
      found = 1;
      break;
    }
  }
  if (!found)
    printf("Error: Book not found\n");
}

/*===Add function===*/
void add(void) {
  char isbn[100];
  book t; // temporary book: copied into the array only when everything is valid
  int i, ok, c;

  if (count >= MAX_BOOKS) {
    printf("Error: The library is full.\n");
    return;
  }
  printf("Enter the ISBN number: ");
  scanf("%99s", isbn);
  if (strlen(isbn) != 13) {
    printf("Error: ISBN must be exactly 13 digits.\n");
    return;
  }
  for (i = 0; i < 13; i++) {
    if (!isdigit((unsigned char)isbn[i])) {
      printf("Error: ISBN must contain digits only.\n");
      return;
    }
  }
  for (i = 0; i < count; i++) // make sure there are no duplicates
  {
    if (strcmp(isbn, b[i].isbn) == 0) {
      printf("Error: Duplicate ISBN.\n");
      return;
    }
  }
  strcpy(t.isbn, isbn);

  printf("Enter the title: ");
  scanf(" %99[^\n]", t.title);
  printf("Enter the author name: ");
  scanf(" %99[^\n]", t.author_name);

  do // ask again until the quantity is a number >= 0
  {
    printf("Enter the quantity: ");
    ok = (scanf("%d", &t.quantity) == 1);
    while ((c = getchar()) != '\n' && c != EOF)
      ; // throw away the rest of the line
    if (!ok || t.quantity < 0) {
      printf("Error: Enter a whole number (0 or more).\n");
      ok = 0;
    }
  } while (!ok);

  do // ask again until the price is a number >= 0
  {
    printf("Enter the price: ");
    ok = (scanf("%f", &t.price) == 1);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.price < 0) {
      printf("Error: Enter a valid price (0 or more).\n");
      ok = 0;
    }
  } while (!ok);

  do // ask again until the date is valid
  {
    printf("Enter the publication date (month-year): ");
    ok = (scanf("%d-%d", &t.pub_date.month, &t.pub_date.year) == 2);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.pub_date.month < 1 || t.pub_date.month > 12 ||
        t.pub_date.year < 1 || t.pub_date.year > 2026) {
      printf("Error: Invalid date. Use month-year, e.g. 12-2008.\n");
      ok = 0;
    }
  } while (!ok);

  b[count] = t;
  count++;
  printf("Book added successfully.\n");
}

/*===Delete function===*/
void delete_book(void) {
  int i;
  char isbn[100];

  printf("Enter the ISBN number of the book you want to delete: ");
  scanf("%99s", isbn);
  if (strlen(isbn) != 13) {
    printf("Error: ISBN must be exactly 13 digits.\n");
    return;
  }
  for (i = 0; i < 13; i++) {
    if (!isdigit((unsigned char)isbn[i])) {
      printf("Error: ISBN must contain digits only.\n");
      return;
    }
  }
  for (i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0)
      break;
  }
  if (i == count) // the loop didn't break: no book has this ISBN
  {
    printf("Error: Book not found\n");
    return;
  }
  b[i] = b[count - 1]; // replace the deleted book with the last one
  count--;
  printf("Book deleted.\n");
}

/*===Print function===*/
void print(void) {
  int i, j, k;
  book temp;

  if (count == 0) {
    printf("No books to print.\n");
    return;
  }

  // sort by title, ignoring upper/lower case ("apple" must come before "Zebra")
  for (i = 0; i < count - 1; i++) {
    for (j = i + 1; j < count; j++) {
      // compare the two titles letter by letter in lower case
      k = 0;
      while (b[i].title[k] != '\0' && b[j].title[k] != '\0' &&
             tolower((unsigned char)b[i].title[k]) ==
                 tolower((unsigned char)b[j].title[k]))
        k++;
      if (tolower((unsigned char)b[i].title[k]) >
          tolower((unsigned char)b[j].title[k])) {
        temp = b[i]; // b[i] comes after b[j], so swap them
        b[i] = b[j];
        b[j] = temp;
      }
    }
  }

  for (i = 0; i < count; i++) {
    printf("ISBN: %s\n", b[i].isbn);
    printf("Title: %s\n", b[i].title);
    printf("Author: %s\n", b[i].author_name);
    printf("Quantity: %d\n", b[i].quantity);
    printf("Price: %.2f$\n", b[i].price);
    printf("Published: %s %d\n\n", month_names[b[i].pub_date.month - 1],
           b[i].pub_date.year);
  }
}

/*===Modify function===*/
void modify(void) {
  char isbn[100];
  book t; // work on a copy so a bad input can't damage the real book
  int i, j, ok, c;

  printf("Enter the ISBN number of the book you want to modify: ");
  scanf("%99s", isbn);
  if (strlen(isbn) != 13) {
    printf("Error: ISBN must be exactly 13 digits.\n");
    return;
  }
  for (i = 0; i < 13; i++) {
    if (!isdigit((unsigned char)isbn[i])) {
      printf("Error: ISBN must contain digits only.\n");
      return;
    }
  }
  for (i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0)
      break;
  }
  if (i == count) {
    printf("Error: Book not found\n");
    return;
  }
  t = b[i];

  printf("Enter the new ISBN number: ");
  scanf("%99s", isbn);
  if (strlen(isbn) != 13) {
    printf("Error: ISBN must be exactly 13 digits.\n");
    return;
  }
  for (j = 0; j < 13; j++) {
    if (!isdigit((unsigned char)isbn[j])) {
      printf("Error: ISBN must contain digits only.\n");
      return;
    }
  }
  for (j = 0; j < count; j++) // the new ISBN must not belong to another book
  {
    if (j != i && strcmp(isbn, b[j].isbn) == 0) {
      printf("Error: Duplicate ISBN.\n");
      return;
    }
  }
  strcpy(t.isbn, isbn);

  printf("Enter the new title: ");
  scanf(" %99[^\n]",
        t.title); // [^\n] reads until the end of the line (spaces allowed)
  printf("Enter the new author name: ");
  scanf(" %99[^\n]", t.author_name);

  do {
    printf("Enter the new quantity: ");
    ok = (scanf("%d", &t.quantity) == 1);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.quantity < 0) {
      printf("Error: Enter a whole number (0 or more).\n");
      ok = 0;
    }
  } while (!ok);

  do {
    printf("Enter the new price: ");
    ok = (scanf("%f", &t.price) == 1);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.price < 0) {
      printf("Error: Enter a valid price (0 or more).\n");
      ok = 0;
    }
  } while (!ok);

  do {
    printf("Enter the new publication date (month-year): ");
    ok = (scanf("%d-%d", &t.pub_date.month, &t.pub_date.year) == 2);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.pub_date.month < 1 || t.pub_date.month > 12 ||
        t.pub_date.year < 1 || t.pub_date.year > 2026) {
      printf("Error: Invalid date. Use month-year, e.g. 12-2008.\n");
      ok = 0;
    }
  } while (!ok);

  b[i] = t; // everything is valid, so now we overwrite the real book
  printf("Book modified successfully.\n");
}

/*===Save function===*/
void save(void) {
  int i;
  FILE *f1;

  f1 = fopen("books.txt", "w");
  if (f1 == NULL) {
    printf("Error: couldn't open books.txt for writing.\n");
    return;
  }
  for (i = 0; i < count; i++) {
    fprintf(f1, "%s,", b[i].isbn);
    fprintf(f1, "%s,", b[i].title);
    fprintf(f1, "%s,", b[i].author_name);
    fprintf(f1, "%d,", b[i].quantity);
    fprintf(f1, "%.2f,", b[i].price);
    fprintf(f1, "%d-%d\n", b[i].pub_date.month, b[i].pub_date.year);
  }
  fclose(f1);
  printf("Books saved successfully.\n");
}

/*===Quit function===*/
void quit(void) {
  char choice[100];
  printf("WARNING: All unsaved changes will be discarded!\n");
  printf("Are you sure you want to quit? (y/n): ");
  scanf("%99s", choice);

  if (strcmp(choice, "y") == 0 || strcmp(choice, "Y") == 0) {
    printf("Goodbye.\n");
    exit(0); // 0 means the program finished normally
  } else if (strcmp(choice, "n") == 0 || strcmp(choice, "N") == 0)
    printf("Quit cancelled.\n");
  else
    printf("Error: Invalid command\n");
}

/*===Main===*/
int main(void) {
  char select[100];

  load(); // Load is called by default
  while (1) {
    printf("\nSELECT(1-7)\n1-ADD\n2-DELETE\n3-SEARCH\n4-PRINT\n5-SAVE\n6-"
           "QUIT\n7-MODIFY\n");
    scanf("%99s", select);

    if (strcmp(select, "1") == 0)
      add();
    else if (strcmp(select, "2") == 0)
      delete_book();
    else if (strcmp(select, "3") == 0)
      search();
    else if (strcmp(select, "4") == 0)
      print();
    else if (strcmp(select, "5") == 0)
      save();
    else if (strcmp(select, "6") == 0)
      quit();
    else if (strcmp(select, "7") == 0)
      modify();
    else
      printf("Error: Invalid command\n");
  }
  return 0;
}
