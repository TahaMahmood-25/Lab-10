#include <stdio.h>
#include <string.h>

// #define Max 10
// #define Len  20

int wordCount(char str[] ) {
    int count = 0, inWord = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] == ' ' || str[i] == '\n') {
            inWord = 0;
        }
        else if(inWord == 0) {
            inWord = 1;
            count++;
        }
    }
    return count;
}

int main () {
    char songs[10][20];
    int n = 0;

    FILE *fptr = fopen("playlist.txt","r"); 
    if (fptr) {
        while (n < 10 && fgets(songs[n], 20, fptr)) {
            songs[n][strcspn(songs[n], "\n")] = '\0';
            n++;
        }
    fclose(fptr);
    }

    while (1) {
        printf("--- Menu ---\n");
        printf("Press 1 for Adding songs\n");
        printf("Press 2 for Searching songs\n");
        printf("Press 3 for Updating songs\n");
        printf("Press 4 for Deleting songs\n");
        printf("Press 0 to exit");
        printf("Enter choice: ");
        char input[20];
        fgets(input, 20, stdin);

        if (strcmp(input, "-1\n") == 0) {
            break;
        }
        int choice;
        scanf("%d", &choice);

        if (choice == 1) {
            if (n >= 10) {
                printf("Playlist is full\n");
                continue;
            }
            printf("Enter new song\n");
            fgets(songs[n],10,stdin);
            songs[n][strcspn(songs[n], "\n")] = '\0';

            int w = wordCount(songs[n]);
            if (w < 5 || w > 7) {
                printf("Title is out of range");
                continue;
            }
        }
        else if (choice == 2) {
            printf("Enter the title to delete\n");
            char title[10];
            fgets(title, 10, stdin);
            title[strcspn(title, "\n")] = '\0';
            
            int found = -1;
            for (int i = 0; i < n; i++) {
                if (strcspn(songs[i], title) == 0) {
                    found = i;
                }
            }

            if (found == -1) {
                printf("Song not found\n");
            }
            else {
                for (int i = found; i < n - 1; i++)
                    strcpy(songs[i], songs[i+1]);
                n--;
                printf("Deleted.\n");
            }
        }
        else if (choice == 3) {
            printf("Enter the title to update \n");
            char old[10];
            fgets(old, 10, stdin);
            old[strcspn(old, "n")] = '\0';

            int index = -1;
            for (int i = 0; i < n; i++) {
                if (strcspn(songs[i], old) == 0) {
                    index = i;
                }
            }
            if (index == -1) {
                printf("Song not found\n");
                continue;
            }

            printf("Enter new title: \n");
            fgets(songs[index], 10, stdin);
            songs[index][strcspn(songs[index], "\n")] = '\0';

            int w = wordCount(songs[index]);
             if (w < 5 || w > 7) {
                printf("Title must be 5–7 words!\n");
                continue;
            }

            printf("Updated.\n");
        }
        else if (choice == 4) {
            printf("ENter title to search: ");
            char search[10];
            fgets(search, 10, stdin);
            search[strcspn(search, "\n")] = '\0';

            int found = 0;
            for (int i = 0; i < n; i++) {
                if (strstr(songs[i],search)) {
                    printf("Found: %s\n", songs[i]);
                    found = i;
                }
            }
            if (found == 0) {
                printf("Not found\n");
            }  
        }
        else {
            printf("Invalid choice\n");
        }
    }

    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(songs[i], songs[j]) > 0) {
                char temp[10];
                strcpy(temp, songs[i]);
                strcpy(songs[i], songs[j]);
                strcpy(songs[j], temp);
            }

    fptr = fopen("playlist.txt", "w");
    for (int i = 0; i < n; i++) {
        fprintf(fptr, "%s\n", songs[i]);
    }
    fclose(fptr);

    printf("\nFinal Playlist :\n");
    for (int i = 0; i < n; i++)
        printf("%s\n", songs[i]);

    return 0;
}