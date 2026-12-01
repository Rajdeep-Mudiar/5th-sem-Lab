#include <stdio.h>
#include <stdlib.h>

int mutex = 1, full = 0, empty = 3, x = 0;

int wait(int s)
{
    return (--s);
}

int signal(int s)
{
    return (++s);
}

void producer()
{
    empty = wait(empty);
    mutex = wait(mutex);

    x++;
    printf("\nproducer produces the item%d\n", x);

    mutex = signal(mutex);
    full = signal(full);
}

void consumer()
{
    full = wait(full);
    mutex = wait(mutex);

    printf("\n consumer consumes item%d\n", x);
    x--;

    mutex = signal(mutex);
    empty = signal(empty);
}

int main()
{
    int n;

    printf("\n1.PRODUCER\n2.CONSUMER\n3.EXIT\n");

    while (1)
    {
        printf("\nENTER YOUR CHOICE\n");
        scanf("%d", &n);

        switch (n)
        {
            case 1:
                if ((mutex == 1) && (empty != 0))
                    producer();
                else
                    printf("BUFFER IS FULL\n");
                break;

            case 2:
                if ((mutex == 1) && (full != 0))
                    consumer();
                else
                    printf("BUFFER IS EMPTY\n");
                break;

            case 3:
                exit(0);

            default:
                printf("INVALID CHOICE\n");
        }
    }

    return 0;
}