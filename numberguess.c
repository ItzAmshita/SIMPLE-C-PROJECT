#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main()
{
    int random,guess;
    int count=0;
    srand(time(NULL));
    random = rand() % 100;
    
    do
    {
        printf("Enter your guess between ( 1 to 100)\n");
        scanf("%d",&guess);
        count++;
        if( guess < random)
        {
            printf("enter a larger number\n");
        }
        else if(guess > random )
        {
            printf("Enter a smaller number\n");
        }
        else
        {
            printf("Congrats you guessed it right in  %d attemps\n",count);
        }


    } while (random != guess);

    printf("\nThankyou for playing\n");
    printf("developed by Amshita.N.U\n"); 

    
}