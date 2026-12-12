#include <stdio.h>
#include <string.h>

#define MAX 100

struct Task {
    int id;
    char name[50];
    char category[30];
    char date[20];
    int completed;
};

struct Task tasks[MAX];
int count = 0;

void addTask() {
    if (count >= MAX) {
        printf("Task list is full!\n");
        return;
    }

    tasks[count].id = count + 1;

    printf("Enter task name: ");
    scanf(" %49[^\n]", tasks[count].name);

    printf("Enter category: ");
    scanf(" %29[^\n]", tasks[count].category);

    printf("Enter maintenance date (DD-MM-YYYY): ");
    scanf("%19s", tasks[count].date);

    tasks[count].completed = 0;
    count++;

    printf("\nTask added successfully!\n");
}

void displayTasks() {
    int i;

    if (count == 0) {
        printf("\nNo maintenance tasks found!\n");
        return;
    }

    printf("\n------ MAINTENANCE TASKS ------\n");

    for (i = 0; i < count; i++) {
        printf("\nTask ID: %d", tasks[i].id);
        printf("\nTask Name: %s", tasks[i].name);
        printf("\nCategory: %s", tasks[i].category);
        printf("\nDate: %s", tasks[i].date);
        printf("\nStatus: %s\n",
            tasks[i].completed ? "Completed" : "Pending");
    }
}

void searchTask() {
    int id, i, found = 0;

    printf("Enter Task ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (tasks[i].id == id) {
            printf("\nTask Found!");
            printf("\nName: %s", tasks[i].name);
            printf("\nCategory: %s", tasks[i].category);
            printf("\nDate: %s", tasks[i].date);
            printf("\nStatus: %s\n",
                tasks[i].completed ? "Completed" : "Pending");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nTask not found!\n");
    }
}

void completeTask() {
    int id, i;

    printf("Enter Task ID to mark completed: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (tasks[i].id == id) {
            tasks[i].completed = 1;
            printf("\nTask marked as completed!\n");
            return;
        }
    }

    printf("\nTask not found!\n");
}

void deleteTask() {
    int id, i, j;

    printf("Enter Task ID to delete: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (tasks[i].id == id) {
            for (j = i; j < count - 1; j++) {
                tasks[j] = tasks[j + 1];
            }

            count--;

            // Renumber remaining tasks
            for (j = 0; j < count; j++) {
                tasks[j].id = j + 1;
            }

            printf("\nTask deleted successfully!\n");
            return;
        }
    }

    printf("\nTask not found!\n");
}

int main() {
    int choice;

    do {
        printf("\n================================\n");
        printf("   HOME MAINTENANCE SCHEDULER\n");
        printf("================================\n");
        printf("1. Add Maintenance Task\n");
        printf("2. Display All Tasks\n");
        printf("3. Search Task\n");
        printf("4. Mark Task as Completed\n");
        printf("5. Delete Task\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTask();
                break;

            case 2:
                displayTasks();
                break;

            case 3:
                searchTask();
                break;

            case 4:
                completeTask();
                break;

            case 5:
                deleteTask();
                break;

            case 6:
                printf("\nThank you for using Home Maintenance Scheduler!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}