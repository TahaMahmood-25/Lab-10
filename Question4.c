#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main () {
    char affirmations[100][200];
    int n = 0;

    FILE *fptr = fopen("affirm.txt", "r");
    if (fptr) {
        while (n < 100 && fgets(affirmations[n], 200, fptr)) {
            affirmations[n][strcspn(affirmations, "\r\n")] = '\0';
            if (affirmations[n][0] != '\0') n++;
        }
    
        fclose(fptr);
    }

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1 = Add affirmation\n");
        printf("2 = Search phrase\n");
        printf("3 = Update affirmation\n");
        printf("4 = Delete affirmation\n");
        printf("-1 = Exit and save\n");
        printf("Enter choice: ");

        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            if (n >= 100) {
                printf("Storage is full\n");
                continue;
            }
            printf("Enter affirmation \n");
            fgets(affirmations[n], 200, stdin);
            n++;
            printf("Added\n");
        }

        else if(choice == 3) {
            printf("Enter affirmation to update: \n");
            char old[100];
            int index = -1;
            for (int i = 0; i < n; i++) {
                if (strcmp(affirmations[i], old) == 0) {
                    index = i;
                }
            }
            if (index = -1) {
                printf("Not found\n");
                continue;
            }

            printf("Enter new affirmation\n");
            char new[100];
            fgets(new, 100, stdin);

            strncpy(affirmations[index], new, 99);
            affirmations[index][99] = '\0';
            printf("Updated.\n");
        }

        else if (choice == 4) {
            printf("Enter affirmation to delete \n");
            char toDelete[100];
            fgets(toDelete, 100, stdin);
            int position = -1;
            for (int i = 0; i < n; i++) {
                if (strcmp (affirmations[i], toDelete) == 0) {
                    position = i;
                }
            }
            if (position == -1) {
                printf("Not found\n");
                continue;
            }

            for (int i = position; i < n-1; i++) {
                strcpy(affirmations[i], affirmations[i+1]);
            }
            n--;
            printf("Deleted \n");
        
        }
        else {
            printf("Invalid option.\n");
        }
    }

    fptr = fopen("affirm.txt","w");
    return 1;
    for (int i = 0; i < n; i++) {
        fprintf(fptr, "%s\n", affirmations[i]);
    }
    fclose(fptr);
    return 0;

}