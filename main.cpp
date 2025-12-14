#include<stdio.h>
#include<string.h>
#define MAX 100

struct cs{
    int id;                
    char name[30];
    char service[100];
};

struct cs queue[MAX];
int front = -1, rear = -1;

void add(){
    if((front==0 && rear==MAX-1) || (rear+1)%MAX == front){
        printf("Queue is Full! Cannot add more customers.\n");
        return;
    }

    int id;
    char name[30], service[100];

    printf("Enter Customer ID: ");
    scanf("%d", &id);
    printf("Enter Customer Name: ");
    scanf(" %[^\n]", name);
    printf("Enter Service Needed: ");
    scanf(" %[^\n]", service);

    if(front == -1){
        front = 0;
    }
    rear = (rear + 1) % MAX;

    queue[rear].id = id;
    strcpy(queue[rear].name, name);
    strcpy(queue[rear].service, service);

    printf("\nCustomer Added Successfully!\n");
}

void serve(){
    if(front == -1){
        printf("No customers to serve!\n");
        return;
    }

    printf("\nServing Customer:\n");
    printf("ID: %d\n", queue[front].id);
    printf("Name: %s\n", queue[front].name);
    printf("Service: %s\n", queue[front].service);

    if(front == rear){
        front = rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
}

void display(){
    if(front == -1){
        printf("No customers in queue.\n");
        return;
    }

    printf("\nRemaining Customers:\n");
    int i = front;
    while(1){
        printf("ID: %d\n", queue[i].id);
        printf("Name: %s\n", queue[i].name);
        printf("Service: %s\n\n", queue[i].service);
        if(i == rear)
            break;
        i = (i + 1) % MAX;
    }
}


void peekCustomer(){
    if(front == -1){
        printf("Queue is empty!\n");
        return;
    }
    printf("\nNext Customer:\n");
    printf("ID: %d\n", queue[front].id);
    printf("Name: %s\n", queue[front].name);
    printf("Service: %s\n", queue[front].service);
}

void clearQueue(){
    front = rear = -1;
    printf("Queue cleared successfully!\n");
}

void queueSize(){
    if(front == -1){
        printf("Queue Size: 0\n");
        return;
    }
    int count = (rear - front + MAX) % MAX + 1;
    printf("Queue Size: %d\n", count);
}

void searchCustomer(){
    if(front == -1){
        printf("Queue is empty!\n");
        return;
    }

    char key[30];
    printf("Enter customer name to search: ");
    scanf(" %[^\n]", key);

    int i = front;
    while(1){
        if(strcmp(queue[i].name, key) == 0){
            printf("\nCustomer Found!\n");
            printf("ID: %d\n", queue[i].id);
            printf("Name: %s\n", queue[i].name);
            printf("Service: %s\n", queue[i].service);
            return;
        }
        if(i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("Customer not found!\n");
}

void addPriorityCustomer(){
    if((front==0 && rear==MAX-1) || (rear+1)%MAX == front){
        printf("Queue is Full! Cannot add VIP customer.\n");
        return;
    }

    int id;
    char name[30], service[100];

    printf("Enter VIP Customer ID: ");
    scanf("%d", &id);
    printf("Enter VIP Customer Name: ");
    scanf(" %[^\n]", name);
    printf("Enter Service Needed: ");
    scanf(" %[^\n]", service);

    if(front == -1){
        front = rear = 0;
    } else {
        front = (front - 1 + MAX) % MAX;
    }

    queue[front].id = id;
    strcpy(queue[front].name, name);
    strcpy(queue[front].service, service);

    printf("VIP Customer Added with Priority!\n");
}


int main(){
    int choice;
    do{
        printf("\n--- Customer Service Queue System ---\n");
        printf("1. Add Customer\n");
        printf("2. Serve Customer\n");
        printf("3. Display Waiting List\n");
        printf("4. Peek Customer\n");
        printf("5. Queue Size\n");
        printf("6. Search Customer\n");
        printf("7. Clear Queue\n");
        printf("8. Add Priority (VIP) Customer\n");
        printf("9. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1: add(); break;
            case 2: serve(); break;
            case 3: display(); break;
            case 4: peekCustomer(); break;
            case 5: queueSize(); break;
            case 6: searchCustomer(); break;
            case 7: clearQueue(); break;
            case 8: addPriorityCustomer(); break;
            case 9: printf("Thank you for using the system!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 9);

    return 0;
}
