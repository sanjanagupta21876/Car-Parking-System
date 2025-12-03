#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_SLOTS 5     
#define RATE_PER_HOUR 10
typedef struct Vehicle {
    char number[20];
    int slot;
    time_t entryTime;
    struct Vehicle* next;
} Vehicle;
typedef struct QueueNode {
    char number[20];
    struct QueueNode* next;
} QueueNode;
QueueNode* front = NULL;
QueueNode* rear = NULL;
int slots[MAX_SLOTS] = {0};
Vehicle* history = NULL;
void enqueue(char number[]) {
    QueueNode* temp = (QueueNode*)malloc(sizeof(QueueNode));
    strcpy(temp->number, number);
    temp->next = NULL;
    if(front == NULL) {
        front = rear = temp;
    } else {
        rear->next = temp;
        rear = temp;
    }
}
char* dequeue() {
    if(front == NULL){
        return NULL;
    }     
    QueueNode* temp = front;
    front = front->next;
    char* num = (char*)malloc(20 * sizeof(char)); 
    strcpy(num, temp->number);                    
    free(temp);
    if(front == NULL){
        rear = NULL;
    } 
    return num;
}
int isQueueEmpty() {
    return front == NULL;
}
int findFreeSlot() {
    for(int i=0; i<MAX_SLOTS; i++) {
        if(slots[i] == 0){
            return i;
        }    
    }
    return -1;
}
void addToHistory(char number[], int slot) {
    Vehicle* temp = (Vehicle*)malloc(sizeof(Vehicle));
    strcpy(temp->number, number);
    temp->slot = slot;
    temp->entryTime = time(NULL);
    temp->next = history;
    history = temp;
}
Vehicle* searchHistory(char number[]) {
    Vehicle* temp = history;
    while(temp != NULL) {
        if(strcmp(temp->number, number) == 0){
            return temp;
        }    
        temp = temp->next;
    }
    return NULL;
}
void vehicleEntry() {
    char number[20];
    printf("Enter Vehicle Number: ");
    scanf("%s", number);
    int slot = findFreeSlot();
    if(slot != -1) {
        slots[slot] = 1;
        addToHistory(number, slot);
        printf("Vehicle %s parked at slot %d.\n", number, slot + 1);
    } else {
        printf("Parking full. Vehicle added to waiting queue.\n");
        enqueue(number);
    }
}
void vehicleExit() {
    char number[20];
    printf("Enter Vehicle Number for Exit: ");
    scanf("%s", number);
    Vehicle* v = searchHistory(number);
    if(v == NULL) {
        printf("Vehicle not found in parking history.\n");
        return;
    }
    time_t exitTime = time(NULL);
    double duration = difftime(exitTime, v->entryTime) / 3600; 
    if(duration < 1){
         duration = 1; 
    }     
    int bill = (int)(duration * RATE_PER_HOUR);
    printf("Vehicle %s exiting from slot %d.\n", number, v->slot + 1);
    printf("Parking Duration: %.2f hours | Bill: %d units\n", duration, bill);
    slots[v->slot] = 0;
    if(!isQueueEmpty()) {
        char* nextVehicle = dequeue();
        int newSlot = findFreeSlot();
        if(newSlot != -1) {
            slots[newSlot] = 1;
            addToHistory(nextVehicle, newSlot);
            printf("Vehicle %s from waiting queue parked at slot %d.\n", nextVehicle, newSlot + 1);
        }
    }
}
void displayParkingStatus() {
    printf("\n Parking Slots Status \n");
    for(int i=0; i<MAX_SLOTS; i++) {
        if(slots[i] == 0)
            printf("Slot %d: Free\n", i+1);
        else {
            Vehicle* v = history;
            char number[20] = "Unknown";
            while(v != NULL) {
                if(v->slot == i) { strcpy(number, v->number); break; }
                v = v->next;
            }
            printf("Slot %d: Occupied by %s\n", i+1, number);
        }
    }
}
void displayWaitingQueue() {
    printf("\n Waiting Queue \n");
    if(isQueueEmpty()) {
        printf("Queue is empty.\n");
        return;
    }
    QueueNode* temp = front;
    while(temp != NULL) {
        printf("%s -> ", temp->number);
        temp = temp->next;
    }
    printf("NULL\n");
}
int main() {
    int choice;
    while(1) {
        printf("\nSMART PARKING LOT\n");
        printf("1. Vehicle Entry\n2. Vehicle Exit\n3. Display Parking Status\n4. Display Waiting Queue\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: vehicleEntry(); break;
            case 2: vehicleExit(); break;
            case 3: displayParkingStatus(); break;
            case 4: displayWaitingQueue(); break;
            case 5: exit(0);
            default: printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}        