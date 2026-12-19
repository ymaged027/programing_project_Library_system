#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct{
int month;
int year;
}publication_date;
typedef struct{
    char isbn[14]; //14 because 13 digit +\0
    char title[100];
    char author_name[100];
    int quantity;
    float price;
    publication_date pub_date;
}book;
/*===Load function===*/
int load(book b[])
{
    int i;
    FILE *f1;
    f1=fopen("book.txt","r");
    if(f1==NULL)
    {
        printf("couldn't open the file");
        exit (1);
    }
    i=0;
    while(!feof(f1))
    {
        fscanf(f1,"%13[^,],",b[i].isbn);//The[^,] its to stop at the first comma & we put it %13 because the fscanf automatically reads the \0
        fscanf(f1,"%99[^,],",b[i].title);
        fscanf(f1,"%99[^,],",b[i].author_name);
        fscanf(f1,"%d,",&b[i].quantity);
        fscanf(f1,"%f,",&b[i].price);
        fscanf(f1,"%d-%d\n",&b[i].pub_date.month,&b[i].pub_date.year);

        //printf("\n%s,%s,%s,%d,%f,%d-%d",b[i].isbn,b[i].title,b[i].author_name,b[i].quantity,b[i].price,b[i].pub_date.month,b[i].pub_date.year);
    i++;
    }
    fclose(f1);
    return i;//thats the number of books//
}
/*===Search function===*/
int search (book b[],int count)
{
   char isbn[14];
   printf("Enter the ISBN number of the book you want to search:");
    scanf("%13s",isbn);
   int found=0;
   for(int i=0;i<count;i++)
   {
       if(strcmp(isbn,b[i].isbn)==0)
       {
          printf("ISBN:%s\n",b[i].isbn);
          printf("Title:%s\n",b[i].title);
          printf("Author:%s\n",b[i].author_name);
          printf("Quantity:%d\n",b[i].quantity);
          printf("Price:%.2f$\n",b[i].price);
          printf("Published:%d %d\n",b[i].pub_date.month,b[i].pub_date.year);
       found=1;
       }
   }
    if(!found)
    {
        printf("Book not found\n");
        return -1;
    }
return 1;
}
/*===Add function===*/
int add(book b[],int count)
{
    char isbn[14];
    printf("Enter the ISBN number:");
    scanf("%13s",isbn);
    for(int i=0;i<count;i++)//to make sure no duplicates//
    {
        if(strcmp(isbn,b[i].isbn)==0)
        {
        printf("BOOK ALREADY EXISTS!\n");
        return count; //returning the original number of books because no book got added//
    }
    }
    strcpy(b[count].isbn,isbn);//like doing b[count]==isbn but we cant do it because its a String//
    printf("Enter the title: ");
    scanf(" %99[^\n]",b[count].title);
    printf("Enter the author name: ");
    scanf(" %99[^\n]",b[count].author_name);
    printf("Enter the quantity: ");
    scanf("%d",&b[count].quantity);
    printf("Enter the price: ");
    scanf("%f",&b[count].price);
    printf("Enter the publication date(month-year): ");
    scanf("%d-%d",&b[count].pub_date.month,&b[count].pub_date.year);

    FILE *f1;
    f1=fopen("book.txt","a");
    if(f1==NULL)
    {
        printf("couldn't open the file");
        exit (1);
    }
    fprintf(f1,"%s,",b[count].isbn);
    fprintf(f1,"%s,",b[count].title);
    fprintf(f1,"%s,",b[count].author_name);
    fprintf(f1,"%d,",b[count].quantity);
    fprintf(f1,"%.2f,",b[count].price);
    fprintf(f1,"%d-%d\n",b[count].pub_date.month,b[count].pub_date.year);
    fclose(f1);
    printf("\nBook added successfully :)");

    return count+1;
}
/*===Delete function===*/
int delete(book b[],int count)
{
    int i;
    char isbn[14];
    printf("Enter the ISBN number of the book you want to delete:");
    scanf("%13s",isbn);
    for(i=0;i<count;i++)
    {
        if (strcmp(isbn,b[i].isbn)==0)
            break;
    }
    if(i==count)//the loop didnt break because the input isbn didnt match any of the books
    {
        printf("Book not found\n");
        return count;
    }
    b[i]=b[count-1];
    count--;
    FILE *f1=fopen("book.txt","w");
    for (int j=0;j<count;j++)//rewrites every remaining book
    {
      fprintf(f1,"%s,",b[j].isbn);
    fprintf(f1,"%s,",b[j].title);
    fprintf(f1,"%s,",b[j].author_name);
    fprintf(f1,"%d,",b[j].quantity);
    fprintf(f1,"%.2f,",b[j].price);
    fprintf(f1,"%d-%d\n",b[j].pub_date.month,b[j].pub_date.year);
    }
    fclose(f1);
    printf("Book deleted\n");
    return count;//returns the new count
}

/*===Print function===*/
void print(book b[], int count)
{
    if (count==0)
    {
        printf("No books to print\n");
        return;
    }

    for(int i=0;i<count-1;i++)
    {
        for (int j=i+1;j<count;j++)
        {
            if (strcmp(b[i].title,b[j].title)>0)
            {
                book temp=b[i];
                b[i]=b[j];
                b[j]=temp;//rearranging
            }
        }
    }

    for (int i=0;i<count;i++)
    {
        printf("ISBN:%s\n", b[i].isbn);
        printf("Title:%s\n", b[i].title);
        printf("Author:%s\n", b[i].author_name);
        printf("Quantity:%d\n", b[i].quantity);
        printf("Price:%.2f$\n", b[i].price);
        printf("Published:%d %d\n\n", b[i].pub_date.month, b[i].pub_date.year);
    }
}
/*===Modify function===*/
int modify(book b[],int count)
{
    char isbn[14];
    int found=0;
    printf("Enter the ISBN number of the book you want to modify:");
    scanf("%13s",isbn);
    int i;
    for(i=0;i<count;i++)
    {
       if(strcmp(isbn,b[i].isbn)==0)
            break;
    }
    if(i==count)
    {
        printf("Book not found\n");
        return -1;
    }
    printf("Enter The new title: ");
    scanf(" %99[^\n]",b[i].title);//[^\n] keeps reading until you hit space
    printf("Enter new author name:\n ");
    scanf(" %99[^\n]",b[i].author_name);
    printf("Enter new quantity:\n ");
    scanf("%d",&b[i].quantity);
    printf("Enter new price:\n ");
    scanf("%f",&b[i].price);
    printf("Enter new publication date (month-year):\n ");
    scanf("%d-%d",&b[i].pub_date.month,&b[i].pub_date.year);
FILE *f1=fopen("book.txt","w");//Normally the fopen("book.txt","w") will clear book.txt but since all
                               //the books are sitting inside b[] array in memory since load(b) already copied them in the main()
    if (f1==NULL)
    {
        printf("couldn't open the file");
        exit(1);
    }

    for (int j=0;j<count;j++)
    {
        fprintf(f1,"%s,",b[j].isbn);
    fprintf(f1,"%s,",b[j].title);
    fprintf(f1,"%s,",b[j].author_name);
    fprintf(f1,"%d,",b[j].quantity);
    fprintf(f1,"%.2f,",b[j].price);
    fprintf(f1,"%d-%d\n",b[j].pub_date.month,b[j].pub_date.year);
    }
printf("Book modified :)\n");

fclose(f1);
return 1;
}








int main() {
    book b[100];
    int count=load(b);//we named it count because we made the function load return i which is the number of books//
    add(b,count);

    return 0;
}
