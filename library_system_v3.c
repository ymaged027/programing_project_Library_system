#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

const char *months[] = {
  "", "January", "February", "March", "April", "May", "June",
  "July", "August", "September", "October", "November", "December"
};

/*===Load function===*/
int load(book b[]) {
  int i;
  FILE *f1;
  f1 = fopen("books.txt", "r");
  if (f1 == NULL) {
    printf("couldn't open the file");
    exit(1); // we used 1 instead of 0 because 1 means it means the code stopped
             // because of an error
  }
  i = 0;
  while (fscanf(f1, " %13[^,],%99[^,],%99[^,],%d,%f,%d-%d",
                b[i].isbn,
                b[i].title,
                b[i].author_name,
                &b[i].quantity,
                &b[i].price,
                &b[i].pub_date.month,
                &b[i].pub_date.year) == 7) {
    i++;
  }
  fclose(f1);
  return i; // thats the number of books//
}

/*===Search function===*/
int search(book b[], int count) {
  char isbn[100];
  int a;
  printf("Enter the ISBN number of the book you want to search:");
  scanf("%99s", isbn);
  while ((a = getchar()) != '\n' && a != EOF)
    ; // clear any extra characters left on the line
  if (strlen(isbn) !=
      13) // condition to make the user put a real ISBN of 13 digit
  {
    printf("Invalid ISBN! Must be 13 digits\n");
    return count;
  }
  for (int i = 0; i < 13;
       i++) // We made it i<13 not i<=13 because the code runs from the 0
            // index,d and why stopping at 12? because the index 13 holds \0
  {
    if (isbn[i] < '0' || isbn[i] > '9') {
      printf("Invalid ISBN! Numbers only\n");
      return count;
    }
  }
  int found = 0;
  for (int i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0) {
      printf("ISBN:%s\n", b[i].isbn);
      printf("Title:%s\n", b[i].title);
      printf("Author:%s\n", b[i].author_name);
      printf("Quantity:%d\n", b[i].quantity);
      printf("Price:%.2f$\n", b[i].price);
      printf("Published:%s %d\n",
             (b[i].pub_date.month >= 1 && b[i].pub_date.month <= 12)
                 ? months[b[i].pub_date.month]
                 : "Unknown",
             b[i].pub_date.year);
      found = 1;
    }
  }
  if (!found) {
    printf("Error: Book not found\n");
    return -1;
  }
  return 1;
}

/*===Add function===*/
int add(book b[], int count) {
  char isbn[100];
  int a;
  printf("Enter the ISBN number:");
  scanf("%99s", isbn);
  while ((a = getchar()) != '\n' && a != EOF)
    ;
  if (strlen(isbn) != 13) {
    printf("Invalid ISBN! Must be 13 digits\n");
    return count;
  }
  for (int i = 0; i < 13; i++) {
    if (isbn[i] < '0' || isbn[i] > '9') {
      printf("Invalid ISBN! Numbers only\n");
      return count;
    }
  }

  for (int i = 0; i < count; i++) // to make sure no duplicates//
  {
    if (strcmp(isbn, b[i].isbn) == 0) {
      printf("Error: Duplicate ISBN.\n");
      return count; // returning the original number of books because no book
                    // got added//
    }
  }
  strcpy(b[count].isbn, isbn); // like doing b[count]==isbn but we cant do it
                               // because its a String//
  printf("Enter the title: ");
  scanf(" %99[^\n]", b[count].title);
  printf("Enter the author name: ");
  scanf(" %99[^\n]", b[count].author_name);
  if (strchr(b[count].title, ',') != NULL ||
      strchr(b[count].author_name, ',') != NULL) {
    printf("Title and author name can't contain a comma \n");
    return count;
  }
  printf("Enter the quantity: ");
  scanf("%d", &b[count].quantity);
  if (b[count].quantity < 0) {
    printf("Enter a positive number or 0\n");
    return count;
  }
  printf("Enter the price: ");
  scanf("%f", &b[count].price);
  if (b[count].price < 0) {
    printf("Enter a positive number or 0\n");
    return count;
  }
  printf("Enter the publication date(month-year): ");
  scanf("%d-%d", &b[count].pub_date.month, &b[count].pub_date.year);
  if (b[count].pub_date.month < 1 || b[count].pub_date.month > 12 ||
      b[count].pub_date.year < 1 || b[count].pub_date.year > 2026)
  // if condition to check if the date is valid
  {
    printf("Invalid date!\n");
    return count;
  }
  printf("\nBook added successfully :)");

  return count + 1;
}

/*===Delete function===*/
int delete(book b[], int count) {
  int i, a;
  char isbn[100];
  printf("Enter the ISBN number of the book you want to delete:");
  scanf("%99s", isbn);
  while ((a = getchar()) != '\n' && a != EOF)
    ;
  if (strlen(isbn) != 13) {
    printf("Invalid ISBN! Must be 13 digits\n");
    return count;
  }
  for (int j = 0; j < 13; j++) {
    if (isbn[j] < '0' || isbn[j] > '9') {
      printf("Invalid ISBN! Numbers only\n");
      return count;
    }
  }
  for (i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0)
      break;
  }

  if (i == count) // the loop didnt break because the input isbn didnt match any
                  // of the books
  {
    printf("Error: Book not found\n");
    return count;
  }
  b[i] = b[count - 1];
  count--;
  printf("Book deleted\n");
  return count; // returns the new count
}

/*===Print function===*/
void print(book b[], int count) {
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
      if (_stricmp(b[i].title, b[j].title) >
          0) // sorting based on title: the if condition checking if the b[i]
             // comes after b[j] in the alphabet if b[i] comes after b[j] we
             // switch them together the _stricmp it works just like the strcmp
             // except it treats the uppercase letter just like the lowercase
      {
        book temp = b[i];
        b[i] = b[j];
        b[j] = temp; // rearranging
      }
    }
  }

  for (int i = 0; i < count; i++) {
    printf("ISBN:%s\n", b[i].isbn);
    printf("Title:%s\n", b[i].title);
    printf("Author:%s\n", b[i].author_name);
    printf("Quantity:%d\n", b[i].quantity);
    printf("Price:%.2f$\n", b[i].price);
    printf("Published:%s %d\n\n",
           (b[i].pub_date.month >= 1 && b[i].pub_date.month <= 12)
               ? months[b[i].pub_date.month]
               : "Unknown",
           b[i].pub_date.year);
  }
}

/*===Modify function===*/
int modify(book b[], int count) {
  char isbn[100];
  int a;
  book t; // copy of book in case of wrong input so it doesn't damage the real
          // book
  printf("Enter the ISBN number of the book you want to modify:");
  scanf("%99s", isbn);
  while ((a = getchar()) != '\n' && a != EOF)
    ;
  if (strlen(isbn) !=
      13) // condition to make the user put a real isbn of 13 digit
  {
    printf("Invalid ISBN! Must be 13 digits\n");
    return count;
  }
  for (int i = 0; i < 13;
       i++) // We made it i<13 not i<=13 because the code runs from the 0
            // index,d and why stopping at 12? because the index 13 holds \0
  {
    if (isbn[i] < '0' || isbn[i] > '9') {
      printf("Invalid ISBN! Numbers only\n");
      return count;
    }
  }
  int i;
  for (i = 0; i < count; i++) {
    if (strcmp(isbn, b[i].isbn) == 0)
      break;
  }
  if (i == count) {
    printf("Error: Book not found\n");
    return count;
  }
  t = b[i]; // the copy of the old book
  printf("Enter The new title: ");
  scanf(" %99[^\n]", t.title); //[^\n] keeps reading until you hit Enter
  printf("Enter new author name:\n ");
  scanf(" %99[^\n]", t.author_name);
  if (strchr(t.title, ',') != NULL || strchr(t.author_name, ',') != NULL) {
    printf("Title and author name can't contain a comma \n");
    return count;
  }
  printf("Enter new quantity:\n ");
  scanf("%d", &t.quantity);
  if (t.quantity < 0) {
    printf("Enter a positive number or 0\n");
    return count;
  }
  printf("Enter new price:\n ");
  scanf("%f", &t.price);
  if (t.price < 0) {
    printf("Enter a positive number or 0\n");
    return count;
  }
  printf("Enter new publication date (month-year):\n ");
  scanf("%d-%d", &t.pub_date.month, &t.pub_date.year);
  if (t.pub_date.month < 1 || t.pub_date.month > 12 || t.pub_date.year < 1 ||
      t.pub_date.year > 2026) {
    printf("Invalid date!\n");
    return count;
  }
  b[i] = t;
  printf("Book modified :)\n");
  return count;
}

/*===Save function===*/
void save(book b[], int count) {
  FILE *f1;
  f1 = fopen("books.txt", "w");
  if (f1 == NULL) {
    printf("couldn't open the file\n");
    exit(1);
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

/*===Quit function===*/
void quit() {
  char choice[3];
  printf("WARNING: All unsaved changes will be discarded!\n");
  printf("Are you sure you want to quit? (y/n): ");
  scanf("%2s", choice);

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
  book b[100];
  char select[8];
  int count = load(b); // we named it count because we made the function load
                       // return i which is the number of books
  while (1) // we chose 1 because it repeats as long as the condition is true
            // "infinite loop" it only stops when the use choses quit
  {
    printf("\nSELECT(1-7)\n1-ADD\n2-DELETE\n3-SEARCH\n4-PRINT\n5-SAVE\n6-"
           "QUIT\n7-MODIFY\n");
    scanf("%7s", select);

    if (strcmp(select, "1") == 0)
      count = add(b, count);
    else if (strcmp(select, "2") == 0)
      count = delete(b, count);
    else if (strcmp(select, "3") == 0)
      search(b, count);
    else if (strcmp(select, "4") == 0)
      print(b, count);
    else if (strcmp(select, "5") == 0)
      save(b, count);
    else if (strcmp(select, "6") == 0)
      quit();
    else if (strcmp(select, "7") == 0)
      modify(b, count);
    else
      printf("Error: Invalid command\n");
  }
  return 0;
}
