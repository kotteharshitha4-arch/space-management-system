#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Mission {
    int id;
    char name[50];
    char agency[50];
    char destination[50];
    int year;
    char status[30];
};

void addMission() {
    struct Mission m;
    FILE *fp = fopen("space.dat", "ab");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("\nEnter Mission ID: ");
    scanf("%d", &m.id);

    printf("Enter Mission Name: ");
    scanf(" %49[^\n]", m.name);

    printf("Enter Space Agency: ");
    scanf(" %49[^\n]", m.agency);

    printf("Enter Destination: ");
    scanf(" %49[^\n]", m.destination);

    printf("Enter Launch Year: ");
    scanf("%d", &m.year);

    printf("Enter Mission Status: ");
    scanf(" %29[^\n]", m.status);

    fwrite(&m, sizeof(m), 1, fp);
    fclose(fp);

    printf("\nMission added successfully!\n");
}

void viewMissions() {
    struct Mission m;
    FILE *fp = fopen("space.dat", "rb");

    if (fp == NULL) {
        printf("\nNo mission records found!\n");
        return;
    }

    printf("\n--- SPACE MISSIONS ---\n");

    while (fread(&m, sizeof(m), 1, fp)) {
        printf("\nMission ID: %d", m.id);
        printf("\nMission Name: %s", m.name);
        printf("\nAgency: %s", m.agency);
        printf("\nDestination: %s", m.destination);
        printf("\nLaunch Year: %d", m.year);
        printf("\nStatus: %s\n", m.status);
    }

    fclose(fp);
}

void searchMission() {
    struct Mission m;
    int id, found = 0;

    FILE *fp = fopen("space.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Mission ID to search: ");
    scanf("%d", &id);

    while (fread(&m, sizeof(m), 1, fp)) {
        if (m.id == id) {
            printf("\nMission Found!\n");
            printf("Name: %s\n", m.name);
            printf("Agency: %s\n", m.agency);
            printf("Destination: %s\n", m.destination);
            printf("Year: %d\n", m.year);
            printf("Status: %s\n", m.status);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nMission not found!\n");

    fclose(fp);
}

void updateMission() {
    struct Mission m;
    int id, found = 0;

    FILE *fp = fopen("space.dat", "rb+");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Mission ID to update: ");
    scanf("%d", &id);

    while (fread(&m, sizeof(m), 1, fp)) {
        if (m.id == id) {
            printf("Enter New Mission Name: ");
            scanf(" %49[^\n]", m.name);

            printf("Enter New Agency: ");
            scanf(" %49[^\n]", m.agency);

            printf("Enter New Destination: ");
            scanf(" %49[^\n]", m.destination);

            printf("Enter New Launch Year: ");
            scanf("%d", &m.year);

            printf("Enter New Status: ");
            scanf(" %29[^\n]", m.status);

            fseek(fp, -(long)sizeof(m), SEEK_CUR);
            fwrite(&m, sizeof(m), 1, fp);

            found = 1;
            printf("\nMission updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("\nMission not found!\n");

    fclose(fp);
}

void deleteMission() {
    struct Mission m;
    int id, found = 0;

    FILE *fp = fopen("space.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("\nFile error!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("\nEnter Mission ID to delete: ");
    scanf("%d", &id);

    while (fread(&m, sizeof(m), 1, fp)) {
        if (m.id == id) {
            found = 1;
        } else {
            fwrite(&m, sizeof(m), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("space.dat");
    rename("temp.dat", "space.dat");

    if (found)
        printf("\nMission deleted successfully!\n");
    else
        printf("\nMission not found!\n");
}

int main() {
    int choice;

    do {
        printf("\n\n================================");
        printf("\n     SPACE MANAGEMENT SYSTEM");
        printf("\n================================");
        printf("\n1. Add Mission");
        printf("\n2. View Missions");
        printf("\n3. Search Mission");
        printf("\n4. Update Mission");
        printf("\n5. Delete Mission");
        printf("\n6. Exit");
        printf("\n================================");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");
            break;
        }

        switch (choice) {
            case 1: addMission(); break;
            case 2: viewMissions(); break;
            case 3: searchMission(); break;
            case 4: updateMission(); break;
            case 5: deleteMission(); break;
            case 6: printf("\nThank you!\n"); break;
            default: printf("\nInvalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}