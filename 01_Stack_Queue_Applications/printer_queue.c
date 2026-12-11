#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

void enqueue(int job)
{
    if (rear == MAX - 1)
    {
        printf("Printer Queue is Full!\n");
        return;
    }

    if (front == -1)
        front = 0;

    queue[++rear] = job;
    printf("Print Job %d Added Successfully.\n", job);
}

void dequeue()
{
    if (front == -1 || front > rear)
    {
        printf("Printer Queue is Empty!\n");
        return;
    }

    printf("Print Job %d Processed Successfully.\n", queue[front++]);

    if (front > rear)
        front = rear = -1;
}

void display()
{
    if (front == -1)
    {
        printf("No Pending Print Jobs.\n");
        return;
    }

    printf("Pending Print Jobs: ");
    for (int i = front; i <= rear; i++)
        printf("%d ", queue[i]);

    printf("\n");
}

int main()
{
    int choice, job;

    while (1)
    {
        printf("\n--- PRINTER QUEUE ---\n");
        printf("1. Add Print Job\n");
        printf("2. Process Print Job\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter Job ID: ");
                scanf("%d", &job);
                enqueue(job);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid Choice!\n");
        }
    }
}