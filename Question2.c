#include <stdio.h>
#include <string.h>

int main () {
    char levels[100][200];
    int n = 0;

    FILE *fptr = fopen("levels.txt","r");
    if (fptr) {
        while (n < 100 && fgets(levels[n], 200, fptr)) {
            levels[n][strspn(levels[n], "\n")] = 0;
            n++;
        }
        fclose(fptr);
    }
    
    while (1) {
        printf("--- MENU ---\n");
        printf("Press 1 for Adding levels\n");
        printf("Press 2 for Searching levels\n");
        printf("Press 3 for Updating levels\n");
        printf("Press 4 for Deleting levels\n");
        printf("Press 0 to exit");

        char input[200];
        fgets(input, 200, stdin);
        if (strcmp(input, "-1\n" == 0)) {
            break;
        }
        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            if (n >= 100) {
                printf("Storage is full\n");
                continue;
            }

            printf("Enter description \n");
            fgets(levels[n], 200, stdin);
            levels[n][strspn(levels[n], "\n")] = '\0';

            n++;
            printf("Level added successfully\n");
        }

        else if(choice == 2) {
            printf("Enter level name \n");
            char search[200];
            fgets(search, 200, stdin);
            search[strspn(search, "\n")] = '\0';
        
            int found = 0;
            for (int i = 0; i < n; i++) {
            if (strcmp(levels[i], search)) {
                printf("Level found at: %s\n", levels[i]);
                found = 1;
            }
        }
        if (found == 0) {
            printf("No match\n");
        }
    }

    else if (choice == 3) {
        printf("Enter level to update\n");
        char old[200];
        fgets(old, 200, stdin);
        old[strcspn(old, "\n")] = '\0';


        int index = -1;
        for (int i = 0; i < n; i++) {
            if (strcmp(levels[i], old) == 0) {
                index = i;
            }
        }
        if (index == -1) {
            printf("Level not found\n");
            continue;
        }
        printf("Enter description\n");
        fgets(levels[index], 200, stdin);
        levels[index][strcspn(levels[index], "\n")] = '\0';

        printf("Description updated\n");
    }
    
    
    else if (choice == 4) {
        printf("Enter the level for which you need to delete the description \n");
        char toDelete[200];
        fgets(toDelete, 200, stdin);
        toDelete[strcspn(toDelete, "\n")] = '\0';

        int position = -1;
        for (int i = 0; i < n; i++) {
            if (strcmp(levels[i], toDelete) == 0) {
                position = i;
            }
        }
        if (position == -1) {
            printf("Level not found \n");
        }
        else {
            for (int i = 0; i < n - 1; i++) {
                strcpy(levels[i], levels[i+1]);
            }
            n--;
            printf("Level Deleted \n");
        }
    }

    else {
        printf("invalid option\n");
    }
    }
    fptr = fopen("levels.txt", "w");
    for (int i = 0; i < n; i++)
        fprintf(fptr, "%s\n", levels[i]);
    fclose(fptr);

    printf("Changes saved.\n");
    return 0;

}
