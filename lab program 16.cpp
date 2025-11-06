#include <stdio.h>
#include <string.h>

struct {
    char dname[10], fname[10][10];
    int fcount;
} dir;

int main() {
    int choice;
    char f[10];
    int i, j;     
    int found, flag;

    strcpy(dir.dname, "MyDir");
    dir.fcount = 0;

    while (1) {
        printf("\n*** Single Level Directory ***\n");
        printf("1. Create File\n2. Delete File\n3. Search File\n4. Display Files\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", dir.fname[dir.fcount]);
                dir.fcount++;
                printf("File created successfully.\n");
                break;

            case 2:
                printf("Enter file name to delete: ");
                scanf("%s", f);
                found = 0;
                for (i = 0; i < dir.fcount; i++) {
                    if (strcmp(f, dir.fname[i]) == 0) {
                        found = 1;
                        for (j = i; j < dir.fcount - 1; j++)
                            strcpy(dir.fname[j], dir.fname[j + 1]);
                        dir.fcount--;
                        printf("File deleted successfully.\n");
                        break;
                    }
                }
                if (!found)
                    printf("File not found.\n");
                break;

            case 3:
                printf("Enter file name to search: ");
                scanf("%s", f);
                flag = 0;
                for (i = 0; i < dir.fcount; i++) {
                    if (strcmp(f, dir.fname[i]) == 0) {
                        printf("File %s found in directory.\n", f);
                        flag = 1;
                        break;
                    }
                }
                if (!flag)
                    printf("File not found.\n");
                break;

            case 4:
                if (dir.fcount == 0)
                    printf("Directory is empty.\n");
                else {
                    printf("Files in directory %s:\n", dir.dname);
                    for (i = 0; i < dir.fcount; i++)
                        printf("%s\n", dir.fname[i]);
                }
                break;

            case 5:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

