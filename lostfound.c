#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// structure 
struct Item {
    int id;
    char name[50];
    char colour[30];
    char location[50];
    char type[10]; // Lost / Found
    struct Item* next;
};
struct Item* head = NULL;

//stack
struct Stack {
    struct Item* data;
    struct Stack* next;
};

struct Stack* top = NULL;
void removeNewline(char str[]) {
    str[strcspn(str, "\n")] = '\0';
}
// stack push
void push(struct Item* newItem) {
    struct Stack* node = (struct Stack*)malloc(sizeof(struct Stack));
    node->data = newItem;
    node->next = top;
    top = node;
}

// display stack 
void displayStack() {
    struct Stack* temp = top;

    if (temp == NULL) {
        printf("\nNo recent items.\n");
        return;
    }

    printf("\n--- Recent Items (Stack) ---\n");

    while (temp != NULL) {
        printf("\nName: %s | Colour: %s | Location: %s | Type: %s\n",
               temp->data->name,
               temp->data->colour,
               temp->data->location,
               temp->data->type);
        temp = temp->next;
    }
}

//add lost

void addLostItem() {
    struct Item* newItem = (struct Item*)malloc(sizeof(struct Item));

    printf("\nEnter ID: ");
    scanf("%d", &newItem->id);
    getchar();

    printf("Enter Item Name: ");
    fgets(newItem->name, 50, stdin);
    removeNewline(newItem->name);

    printf("Enter Colour: ");
    fgets(newItem->colour, 30, stdin);
    removeNewline(newItem->colour);

    printf("Enter Location: ");
    fgets(newItem->location, 50, stdin);
    removeNewline(newItem->location);

    strcpy(newItem->type, "Lost");

    newItem->next = head;
    head = newItem;

    push(newItem);

    printf("\nLost item added successfully!\n");
}

//add found
void addFoundItem() {
    struct Item* newItem = (struct Item*)malloc(sizeof(struct Item));
    printf("\nEnter ID: ");
    scanf("%d", &newItem->id);
    getchar();
    printf("Enter Item Name: ");
    fgets(newItem->name, 50, stdin);
    removeNewline(newItem->name);
    printf("Enter Colour: ");
    fgets(newItem->colour, 30, stdin);
    removeNewline(newItem->colour);
    printf("Enter Location: ");
    fgets(newItem->location, 50, stdin);
    removeNewline(newItem->location);
    strcpy(newItem->type, "Found");
    newItem->next = head;
    head = newItem;

    push(newItem);
    printf("\nFound item added successfully!\n");
}

//display
void displayItems() {
    struct Item* temp = head;
    if (temp == NULL) {
        printf("\nNo items available.\n");
        return;
    }
    printf("\n--- All Items ---\n");

    while (temp != NULL) {
        printf("\nID: %d", temp->id);
        printf("\nName: %s", temp->name);
        printf("\nColour: %s", temp->colour);
        printf("\nLocation: %s", temp->location);
        printf("\nType: %s\n", temp->type);

        temp = temp->next;
    }
}

//match
void matchItems() {
    struct Item *i, *j;
    int found = 0;

    for (i = head; i != NULL; i = i->next) {

        if (strcmp(i->type, "Lost") != 0)
            continue;

        for (j = head; j != NULL; j = j->next) {

            if (strcmp(j->type, "Found") != 0)
                continue;

            if (strcmp(i->name, j->name) == 0 &&
                strcmp(i->colour, j->colour) == 0 &&
                strcmp(i->location, j->location) == 0) {

                printf("\nMATCH FOUND!\n");
                printf("Item: %s | Colour: %s | Location: %s\n",
                       i->name, i->colour, i->location);
                printf("Lost ID: %d | Found ID: %d\n", i->id, j->id);

                found = 1;
            }
        }
    }

    if (!found)
        printf("\nNo matches found.\n");
}
int main() {
    int choice;

    while (1) {
        printf("\n===== Lost and Found System =====\n");
        printf("1. Report Lost Item\n");
        printf("2. Report Found Item\n");
        printf("3. Display Items\n");
        printf("4. Match Items\n");
        printf("5. Show Recent (Stack)\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addLostItem(); break;
            case 2: addFoundItem(); break;
            case 3: displayItems(); break;
            case 4: matchItems(); break;
            case 5: displayStack(); break;
            case 6: exit(0);
            default: printf("\nInvalid choice!\n");
        }
    }
}