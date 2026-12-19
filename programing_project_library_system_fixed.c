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
  char isbn[14]; // 14 because 13 digit +\0
  char title[100];
  char author_name[100];
  int quantity;
  float price;
  publication_date pub_date;
} book;

/*===Global variables===*/
book b[MAX_BOOKS]; // the library
int count = 0;     // number of books currently in the library

const char *month_names[] = {"",        "January",   "February", "March",
                             "April",   "May",       "June",     "July",
                             "August",  "September", "October",  "November",
                             "December"}; // index 0 is empty so month 1 =
                                          // January

/*===Helper: compare two strings ignoring upper/lower case===*/
int compare_ignore_case(const char *s1, const char *s2) {
  while (*s1 && *s2) {
    int c1 = tolower((unsigned char)*s1);
    int c2 = tolower((unsigned char)*s2);
    if (c1 != c2)
      return c1 - c2;
    s1++;
    s2++;
  }
  return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

/*===Load function===*/
int load(void) {
  int i, k, ok, fields;
  char line[500];
  book t;
  FILE *f1;
  f1 = fopen("books.txt", "r");
  if (f1 == NULL) {
    // the file doesn't exist yet (first run), so we start with an empty library
    // instead of stopping the program
    printf("couldn't open the file, starting with an empty library\n");
    return 0;
  }
  i = 0;
  // we read one line at a time with fgets instead of feof, because feof only
  // becomes true AFTER a failed read, which gave us a garbage book at the end
  while (i < MAX_BOOKS && fgets(line, sizeof(line), f1) != NULL) {
    // sscanf returns how many fields it filled, so we can know if the line is
    // complete
    fields = sscanf(line, " %13[^,],%99[^,],%99[^,],%d,%f,%d-%d", t.isbn,
                    t.title, t.author_name, &t.quantity, &t.price,
                    &t.pub_date.month, &t.pub_date.year);
    ok = (fields == 7 && strlen(t.isbn) == 13);
    for (k = 0; ok && k < 13; k++) // the isbn must be digits only
    {
      if (t.isbn[k] < '0' || t.isbn[k] > '9')
        ok = 0;
    }
    if (ok && (t.pub_date.month < 1 || t.pub_date.month > 12 ||
               t.pub_date.year < 1 || t.pub_date.year > 2026))
      ok = 0;
    if (ok && (t.quantity < 0 || t.price < 0))
      ok = 0;
    if (ok) // we only keep the line if everything in it is valid
    {
      b[i] = t;
      i++;
    }
  }
  fclose(f1);
  return i; // thats the number of books//
}

/*===Search function===*/
void search(void) {
  char isbn[100]; // bigger than 14 so a too long isbn is detected and not cut
  printf("Enter the ISBN number of the book you want to search:");
  scanf("%99s", isbn);
  if (strlen(isbn) !=
      13) // condition to make the user put a real ISBN of 13 digit
  {
    printf("Error: Invalid ISBN! Must be 13 digits\n");
    return;
  }
  for (int i = 0; i < 13;
       i++) // We made it i<13 not i<=13 because the code runs from the 0
            // index, so the last digit is index 12 and index 13 holds \0
  {
    if (isbn[i] < '0' || isbn[i] > '9') {
      printf("Error: Invalid ISBN! Numbers only\n");
      return;
    }
  }
  int found = 0;
  for (int i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0) {
      printf("ISBN: %s\n", b[i].isbn);
      printf("Title: %s\n", b[i].title);
      printf("Author: %s\n", b[i].author_name);
      printf("Quantity: %d\n", b[i].quantity);
      printf("Price: %.2f$\n", b[i].price);
      printf("Published: %s %d\n", month_names[b[i].pub_date.month],
             b[i].pub_date.year);
      found = 1;
    }
  }
  if (!found) {
    printf("Error: Book not found\n");
  }
}

/*===Add function===*/
void add(void) {
  char isbn[100];
  book t; // temporary book: we copy it to the array only when everything is
          // valid
  int ok, c;

  if (count >= MAX_BOOKS) // the array only has place for 100 books
  {
    printf("Error: The library is full!\n");
    return;
  }
  printf("Enter the ISBN number:");
  scanf("%99s", isbn);
  if (strlen(isbn) != 13) {
    printf("Error: Invalid ISBN! Must be 13 digits\n");
    return;
  }
  for (int i = 0; i < 13; i++) {
    if (isbn[i] < '0' || isbn[i] > '9') {
      printf("Error: Invalid ISBN! Numbers only\n");
      return;
    }
  }

  for (int i = 0; i < count; i++) // to make sure no duplicates//
  {
    if (strcmp(isbn, b[i].isbn) == 0) {
      printf("Error: Duplicate ISBN.\n");
      return; // no book got added, so count stays the same
    }
  }
  strcpy(t.isbn, isbn); // like doing t.isbn==isbn but we cant do it
                        // because its a String//

  printf("Enter the title: ");
  scanf(" %99[^\n]", t.title);
  while ((c = getchar()) != '\n' && c != EOF)
    ; // throw away extra characters if the title was too long
  printf("Enter the author name: ");
  scanf(" %99[^\n]", t.author_name);
  while ((c = getchar()) != '\n' && c != EOF)
    ;
  // a comma would break the file format (we split the fields by commas)
  if (strchr(t.title, ',') != NULL || strchr(t.author_name, ',') != NULL) {
    printf("Error: Title and author can't contain a comma!\n");
    return;
  }

  do // ask again until the quantity is a number >= 0
  {
    printf("Enter the quantity: ");
    ok = (scanf("%d", &t.quantity) == 1); // scanf returns 1 if it read a number
    while ((c = getchar()) != '\n' && c != EOF)
      ; // throw away the rest of the line
    if (!ok || t.quantity < 0) {
      printf("Invalid quantity! Enter a whole number (0 or more)\n");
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
      printf("Invalid price! Enter a number (0 or more)\n");
      ok = 0;
    }
  } while (!ok);

  do // ask again until the date is valid
  {
    printf("Enter the publication date(month-year): ");
    ok = (scanf("%d-%d", &t.pub_date.month, &t.pub_date.year) == 2);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.pub_date.month < 1 || t.pub_date.month > 12 ||
        t.pub_date.year < 1 || t.pub_date.year > 2026)
    // if condition to check if the date is valid
    {
      printf("Invalid date! Use month-year, for example 12-2008\n");
      ok = 0;
    }
  } while (!ok);

  b[count] = t; // everything is valid so now we add the book
  count++;
  printf("\nBook added successfully :)\n");
}

/*===Delete function===*/
void delete(void) {
  int i;
  char isbn[100];
  printf("Enter the ISBN number of the book you want to delete:");
  scanf("%99s", isbn);
  if (strlen(isbn) != 13) {
    printf("Error: Invalid ISBN! Must be 13 digits\n");
    return;
  }
  for (i = 0; i < 13; i++) {
    if (isbn[i] < '0' || isbn[i] > '9') {
      printf("Error: Invalid ISBN! Numbers only\n");
      return;
    }
  }
  for (i = 0; i < count; i++)
    if (strcmp(isbn, b[i].isbn) == 0)
      break;

  if (i == count) // the loop didnt break because the input isbn didnt match any
                  // of the books
  {
    printf("Error: Book not found\n");
    return;
  }
  b[i] = b[count - 1]; // replace the deleted book with the last one
  count--;
  printf("Book deleted\n");
}

/*===Print function===*/
void print(void) {
  if (count == 0) {
    printf("No books to print\n");
    return;
  }

  for (int i = 0; i < count - 1;
       i++) // we make it count-1 because if we did count only there will be
            // nothing after it to compare it and arrange it
  {
    for (int j = i + 1; j < count; j++) // checks the book after the b[i]
    {
      if (compare_ignore_case(b[i].title, b[j].title) >
          0) // sorting based on title: the if condition checking if the b[i]
             // comes after b[j] in the alphabet if b[i] comes after b[j] we
             // switch them together
      {
        book temp = b[i];
        b[i] = b[j];
        b[j] = temp; // rearranging
      }
    }
  }

  for (int i = 0; i < count; i++) {
    printf("ISBN: %s\n", b[i].isbn);
    printf("Title: %s\n", b[i].title);
    printf("Author: %s\n", b[i].author_name);
    printf("Quantity: %d\n", b[i].quantity);
    printf("Price: %.2f$\n", b[i].price);
    printf("Published: %s %d\n\n", month_names[b[i].pub_date.month],
           b[i].pub_date.year);
  }
}

/*===Modify function===*/
void modify(void) {
  char isbn[100];
  book t; // we work on a copy so a wrong input can't damage the real book
  int ok, c;
  printf("Enter the ISBN number of the book you want to modify:");
  scanf("%99s", isbn);
  if (strlen(isbn) !=
      13) // condition to make the user put a real isbn of 13 digit
  {
    printf("Error: Invalid ISBN! Must be 13 digits\n");
    return;
  }
  for (int i = 0; i < 13;
       i++) // We made it i<13 not i<=13 because the code runs from the 0
            // index, so the last digit is index 12 and index 13 holds \0
  {
    if (isbn[i] < '0' || isbn[i] > '9') {
      printf("Error: Invalid ISBN! Numbers only\n");
      return;
    }
  }
  int i;
  for (i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0)
      break;
  }
  if (i == count) {
    printf("Error: Book not found\n");
    return;
  }
  t = b[i]; // copy the old book, we change the copy only

  printf("Enter The new title: ");
  scanf(" %99[^\n]", t.title); //[^\n] keeps reading until the end of the line
                               // (spaces are allowed)
  while ((c = getchar()) != '\n' && c != EOF)
    ; // throw away extra characters if the title was too long
  printf("Enter new author name: ");
  scanf(" %99[^\n]", t.author_name);
  while ((c = getchar()) != '\n' && c != EOF)
    ;
  if (strchr(t.title, ',') != NULL || strchr(t.author_name, ',') != NULL) {
    printf("Error: Title and author can't contain a comma!\n");
    return;
  }

  do {
    printf("Enter new quantity: ");
    ok = (scanf("%d", &t.quantity) == 1);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.quantity < 0) {
      printf("Invalid quantity! Enter a whole number (0 or more)\n");
      ok = 0;
    }
  } while (!ok);

  do {
    printf("Enter new price: ");
    ok = (scanf("%f", &t.price) == 1);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.price < 0) {
      printf("Invalid price! Enter a number (0 or more)\n");
      ok = 0;
    }
  } while (!ok);

  do {
    printf("Enter new publication date (month-year): ");
    ok = (scanf("%d-%d", &t.pub_date.month, &t.pub_date.year) == 2);
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    if (!ok || t.pub_date.month < 1 || t.pub_date.month > 12 ||
        t.pub_date.year < 1 || t.pub_date.year > 2026) {
      printf("Invalid date! Use month-year, for example 12-2008\n");
      ok = 0;
    }
  } while (!ok);

  b[i] = t; // everything is valid so now we overwrite the real book
  printf("Book modified :)\n");
}

/*===Save function===*/
void save(void) {
  FILE *f1;
  f1 = fopen("books.txt", "w");
  if (f1 == NULL) {
    printf("couldn't open the file\n");
    return; // we return instead of exit so the user doesn't lose the books in
            // the memory
  }
  for (int i = 0; i < count; i++) {
    fprintf(f1, "%s,", b[i].isbn);
    fprintf(f1, "%s,", b[i].title);
    fprintf(f1, "%s,", b[i].author_name);
    fprintf(f1, "%d,", b[i].quantity);
    fprintf(f1, "%.2f,", b[i].price);
    fprintf(f1, "%d-%d\n", b[i].pub_date.month, b[i].pub_date.year);
  }

  fclose(f1);
  printf("Books saved successfully :)\n");
}
//

/*===Quit function===*/
void quit() {
  char choice[100];
  printf("WARNING: All unsaved changes will be discarded!\n");
  printf("Are you sure you want to quit? (y/n): ");
  if (scanf("%99s", choice) != 1) // input ended (EOF), so we stop to avoid an
                                  // infinite loop
    exit(0);

  if (strcmp(choice, "y") == 0 || strcmp(choice, "Y") == 0) {
    printf("Done\n");
    exit(0); // we used exit because the function is void we cant use return
             // we did 0 instead of 1 because 0 means it finished normally
             // without errors
  } else if (strcmp(choice, "n") == 0 || strcmp(choice, "N") == 0) {
    printf("Quit cancelled.\n");
  } else {
    printf("Choose a valid letter y or n\n");
  }
}

/*===Main===*/
int main() {
  char select[100];
  count = load(); // we named it count because we made the function load
                  // return i which is the number of books
  while (1) // we chose 1 because it repeats as long as the condition is true
            // "infinite loop" it only stops when the use choses quit
  {
    printf("\nSELECT(1-7)\n1-ADD\n2-DELETE\n3-SEARCH\n4-PRINT\n5-SAVE\n6-"
           "QUIT\n7-MODIFY\n");
    if (scanf("%99s", select) != 1) // scanf returns 1 if it read something, if
                                    // not the input ended so we stop
      exit(0);

    if (strcmp(select, "1") == 0)
      add();
    else if (strcmp(select, "2") == 0)
      delete();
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
