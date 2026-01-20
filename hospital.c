#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

struct hospital
{
    char age[20];
    char name[20];
    char pid[10];
    char gender;
    char doctor[20];
    char department[20];
};

void addpatient(struct hospital p);
void viewpatient(struct hospital p);
void searchpatient(struct hospital p);
void assigndoctor(struct hospital p);
void dischargepatient(struct hospital p);
void clearInputBuffer();

int main()
{
    struct hospital p;
    int c;
    int patientcount = 0;

    do
    {
        printf("\n-------------MENU-----------\n");
        printf("1. ADD PATIENT\n");
        printf("2. VIEW PATIENT\n");
        printf("3. SEARCH PATIENT\n");
        printf("4. ASSIGN DOCTOR\n");
        printf("5. DISCHARGE THE PATIENT\n");
        printf("6. EXIT\n");

        printf("enter the choice\n");
        scanf("%d", &c);
void clearInputBuffer();
        

        switch (c)
        {
        case 1:
            addpatient(p);
            break;

        case 2:
            viewpatient(p);
            break;

        case 3:
            searchpatient(p);
            break;

        case 4:
            assigndoctor(p);
            break;

        case 5:
            dischargepatient(p);
            break;

        case 6:
            printf("exiting programme");
            break;

        default:
            printf("try again");
            break;
        }
    } while (c != 6);

    return 0;
}


void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}




void addpatient(struct hospital p)
{
    int n, i;
    printf("enter the name of patient:");
    scanf("%s", &p.name);
    printf("enter the age :");
    scanf("%d", &p.age);
    printf("enter the gender:");
    scanf("%s", &p.gender);

    srand(time(NULL));
    int z = rand();

    printf("id:%d\n", z);

    char filename[50];

    // Open a file in writing mode
    sprintf(filename, "patient_%d.txt", z);
    FILE *fp = fopen(filename, "a");
    printf("successfully enter the detsails of the patient");
    fprintf(fp, "name:%s\n", p.name);
    fprintf(fp, "age:%d\n", p.age);
    fprintf(fp, "gender:%c\n", p.gender);
    fprintf(fp, "ID:%d\n", z);

    fclose(fp);

    // list of patient
    FILE *v = fopen("hospital.txt", "a");
    printf("NAME ID\n");
    fprintf(fp, "name:%s\t", p.name);
    fprintf(fp, "ID:%d", z);
    fprintf(v, "\n");
    fclose(v);
}

void viewpatient(struct hospital p)
{
    char line[1000];
    FILE *s = fopen("hospital.txt", "r");
    if (s == NULL)
    {
        printf("no record found");
    }
    while (fgets(line, sizeof(line), s) != NULL)
    {
        printf("%s", line);
    }

    fclose(s);
}

void searchpatient(struct hospital p)
{
    int id;
    printf("enter the id of the patient");
    scanf("%d", &id);

    char filename[500];

    // Open a file in writing mode
    sprintf(filename, "patient_%d.txt", id);
    FILE *fp = fopen(filename, "r");
    while (fgets(filename, sizeof(filename), fp) != NULL)
    {
        printf("%s", filename);
    }

    fclose(fp);
}

void assigndoctor(struct hospital p)
{

    int id;

    printf("enter the id of the patient");
    scanf("%d", &id);

    printf("enter the doctor name:");
    scanf("%s", &p.doctor);

    printf("enter the department:");
    scanf("%s", &p.department);

    char filename[500];

    // Open a file in writing mode
    sprintf(filename, "patient_%d.txt", id);
    FILE *fp = fopen(filename, "a");
    fprintf(fp, "doctor:%s", &p.doctor);
    fprintf(fp, "department:%s", &p.department);

    fclose(fp);
}

void dischargepatient(struct hospital p)
{
    int id;
    char line[200];

    printf("Enter patient ID to discharge: ");
    scanf("%d", &id);

    FILE *fp = fopen("hospital.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("No records found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        int file_id;

        // extract ID from line
        sscanf(line, "name:%*s ID:%d", &file_id);

        if (file_id != id)
        {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("hospital.txt");
    rename("temp.txt", "hospital.txt");

    // delete individual patient file
    char filename[50];
    sprintf(filename, "patient_%d.txt", id);
    remove(filename);

    printf("Patient discharged successfully.\n");
}