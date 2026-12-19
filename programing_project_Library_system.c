#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*===Book structure===*/
typedef struct
{
    int month;
    int year;
}publication_date;

typedef struct
{
    char isbn[14]; //14 because 13 digit +\0
    char title[100];
    char author_name[100];
    int quantity;
    float price;
    publication_date pub_date;
} book;




/*===Load function===*/
int load(book b[])
{
    int i;
    FILE *f1;
    f1=fopen("book.txt","r");
    if(f1==NULL)
    {
        printf("couldn't open the file");
        exit (1);//we used 1 instead of 0 because 1 means it means the code stopped because of an error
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
    if (strlen(isbn) != 13)//condition to make the user put a real ISBN of 13 digit
    {
        printf("Invalid ISBN! Must be 13 digits\n");
        return count;
    }
    for (int i = 0; i < 13; i++)//We made it i<13 not i<=13 because the code runs from the 0 index,d and why stopping at 12? because the index 13 holds \0
    {
        if (isbn[i]<'0'||isbn[i]>'9')
        {
            printf("Invalid ISBN! Numbers only\n");
            return count;
        }
    }
    int found=0;
    for(int i=0; i<count; i++)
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
    if (strlen(isbn) != 13)
    {
        printf("Invalid ISBN! Must be 13 digits\n");
        return count;
    }
    for (int i = 0; i < 13; i++)
    {
        if (isbn[i]<'0'||isbn[i]>'9')
        {
            printf("Invalid ISBN! Numbers only\n");
            return count;
        }
    }


    for(int i=0; i<count; i++) //to make sure no duplicates//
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
 if (b[count].pub_date.month<1||b[count].pub_date.month>12||b[count].pub_date.year<1||b[count].pub_date.year>2026)
    //if condition to check if the date is valid
    {
        printf("Invalid date!\n");
        return count;
    }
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
    for(i=0; i<count; i++)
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
    for (int j=0; j<count; j++) //rewrites every remaining book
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

    for(int i=0; i<count-1; i++)//we make it count-1 because if we did count only there will be nothing after it to compare it and arrange it
    {
        for (int j=i+1; j<count; j++)//checks the book after the b[i]
        {
            if (strcmp(b[i].title,b[j].title)>0)//sorting based on title: the if condition checking if the b[i] comes after b[j] in the alphabet
                                                //if b[i] comes after b[j] we switch them together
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
    if (strlen(isbn) != 13)//condition to make the user put a real isbn of 13 digit
    {
        printf("Invalid ISBN! Must be 13 digits\n");
        return count;
    }
    for (int i = 0; i < 13; i++)//We made it i<13 not i<=13 because the code runs from the 0 index,d and why stopping at 12? because the index 13 holds \0
    {
        if (isbn[i]<'0'||isbn[i]>'9')
        {
            printf("Invalid ISBN! Numbers only\n");
            return count;
        }
    }
    int i;
    for(i=0; i<count; i++)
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
    if (b[count].pub_date.month<1||b[count].pub_date.month>12||b[count].pub_date.year<1||b[count].pub_date.year>2026)
    {
        printf("Invalid date!\n");
        return count;
    }
    FILE *f1=fopen("book.txt","w");//Normally the fopen("book.txt","w") will clear book.txt but since all
    //the books are sitting inside b[] array in memory since load(b) already copied them in the main() it will not clear the book.txt
    if (f1==NULL)
    {
        printf("couldn't open the file");
        exit(1);
    }

    for (int j=0; j<count; j++)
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




/*===Save function===*/
void save(book b[], int count)
{
    FILE *f1;
    f1=fopen("book.txt","w");
    if(f1==NULL)
    {
        printf("couldn't open the file\n");
        exit(1);
    }
    for (int i=0;i<count;i++)
    {
        fprintf(f1,"%s,",b[i].isbn);
        fprintf(f1,"%s,",b[i].title);
        fprintf(f1,"%s,",b[i].author_name);
        fprintf(f1,"%d,",b[i].quantity);
        fprintf(f1,"%.2f,",b[i].price);
        fprintf(f1,"%d-%d\n",b[i].pub_date.month,b[i].pub_date.year);
    }

    fclose(f1);
    printf("Books saved successfully :)\n");
}




/*===Quit function===*/
void quit()
{
    char choice[3];
    printf("WARNING: All unsaved changes will be discarded!\n");
    printf("Are you sure you want to quit? (y/n): ");
    scanf("%2s", choice);

    if (strcmp(choice,"y")==0||strcmp(choice,"Y")==0)
    {
        printf("Done\n");
        exit(0);//we used exit because the function is void we cant use return
                //we did 0 instead of 1 because 0 means it finished normally without errors
    }
   else if(strcmp(choice,"n")==0||strcmp(choice,"N")==0)
    {
        printf("Quit cancelled.\n");
    }
    else
    {
        printf("Choose a valid letter y or n\n");
    }
}




/*===Main===*/
int main()
{
    book b[100];
    char select[8];
    int count=load(b);//we named it count because we made the function load return i which is the number of books
    while (1)//we chose 1 because it repeats as long as the condition is true "infinite loop" it only stops when the use choses quit
    {
        printf("\nSELECT(1-7)\n1-ADD\n2-DELETE\n3-SEARCH\n4-PRINT\n5-SAVE\n6-QUIT\n7-MODIFY\n");
        scanf("%7s", select);

        if (strcmp(select,"1")==0)
            count=add(b,count);
        else if (strcmp(select,"2")==0)
            count=delete(b,count);
        else if (strcmp(select,"3")==0)
            search(b,count);
        else if (strcmp(select,"4")==0)
            print(b, count);
        else if (strcmp(select,"5")==0)
            save(b,count);
        else if (strcmp(select,"6")==0)
            quit();
        else if (strcmp(select,"7")==0)
            modify(b,count);
        else
            printf("Invalid choice! Enter 1-7.\n");
    }
    return 0;
}
