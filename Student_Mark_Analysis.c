#include <stdio.h>
#include <string.h>

int main()
{
    int roll[100], marks[100][6], total[100];
    char name[100][30], dept[100][20], grade[100];
    float avg[100], sum, classAvg;
    int n, i, j, choice, search, found;
    int pass, fail, high, low;
    int index[100], temp;
    printf("Enter Number of Students: ");
    scanf("%d", &n);
    if (n <= 0 || n > 100)
    {
        printf("Invalid Number of Students!");
        return 0;
    }


    for (i = 0; i < n; i++)
    {
        printf("\n--- Student %d Details ---\n", i + 1);
        printf("Enter Student Name: ");
        scanf(" %29[^\n]", name[i]);
        printf("Enter Roll Number: ");
        scanf("%d", &roll[i]);
        printf("Enter Department Name: ");
        scanf(" %19s", dept[i]);

        total[i] = 0;
        for (j = 0; j < 6; j++)
        {
            printf("Enter Subject %d Mark: ", j + 1);
            scanf("%d", &marks[i][j]);

            if (marks[i][j] < 0 || marks[i][j] > 100)
            {
                printf("Invalid Mark! Enter Again.\n");
                j--;
                continue;
            }

            total[i] += marks[i][j];
        }

        avg[i] = total[i] / 6.0;
        if (avg[i] >= 90)
            grade[i] = 'O';
        else if (avg[i] >= 80)
            grade[i] = 'A';
        else if (avg[i] >= 70)
            grade[i] = 'B';
        else if (avg[i] >= 50)
            grade[i] = 'C';
        else if (avg[i] >= 40)
            grade[i] = 'D';
        else
            grade[i] = 'F';

        for (j = 0; j < 6; j++)
        {
            if (marks[i][j] < 40)
                grade[i] = 'F';
        }
    }


    do
    {
        printf("\n===== STUDENT MARKS ANALYSIS =====\n");
        printf("1. Display Student Details\n");
        printf("2. Highest, Lowest and Class Average\n");
        printf("3. Pass and Fail Count\n");
        printf("4. Search Student\n");
        printf("5. Merit List\n");
        printf("6. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("\nName\tRoll\tDepartment\tTotal\tAverage\tGrade\n");
                for (i = 0; i < n; i++)
                {
                    printf("%s\t%d\t%s\t\t%d\t%.2f\t%c\n",
                    name[i], roll[i], dept[i],
                    total[i], avg[i], grade[i]);
                }
                break;
            case 2:
                high = 0;
                low = 0;
                sum = 0;
                for (i = 0; i < n; i++)
                {
                    if (total[i] > total[high])
                        high = i;
                    if (total[i] < total[low])
                        low = i;
                    sum += total[i];
                }
                classAvg = sum / n;
                printf("\nHighest: %s - %d\n",
                name[high], total[high]);
                printf("Lowest: %s - %d\n",
                name[low], total[low]);
                printf("Class Average: %.2f\n", classAvg);
                break;
            case 3:
                pass = 0;
                fail = 0;
                for (i = 0; i < n; i++)
                {
                    if (grade[i] == 'F')
                        fail++;
                    else
                        pass++;
                }
                printf("\nPass Students: %d\n", pass);
                printf("Fail Students: %d\n", fail);
                break;
            case 4:
                printf("Enter Roll Number: ");
                scanf("%d", &search);
                found = 0;
                for (i = 0; i < n; i++)
                {
                    if (roll[i] == search)
                    {
                        printf("\nStudent Name: %s\n", name[i]);
                        printf("Roll Number: %d\n", roll[i]);
                        printf("Department: %s\n", dept[i]);
                        printf("Total: %d\n", total[i]);
                        printf("Average: %.2f\n", avg[i]);
                        printf("Grade: %c\n", grade[i]);

                        found = 1;
                        break;
                    }
                }
                if (found == 0)
                    printf("Student Not Found!\n");
                break;
            case 5:
                for (i = 0; i < n; i++)
                    index[i] = i;
                for (i = 0; i < n - 1; i++)
                {
                    for (j = 0; j < n - i - 1; j++)
                    {
                        if (total[index[j]] < total[index[j + 1]])
                        {
                            temp = index[j];
                            index[j] = index[j + 1];
                            index[j + 1] = temp;
                        }
                    }
                }
                printf("\n===== MERIT LIST =====\n");
                for (i = 0; i < n; i++)
                {
                    j = index[i];
                    printf("%d. %s - Roll %d - %s - Total %d\n",
                    i + 1, name[j], roll[j], dept[j], total[j]);
                }
                break;
            case 6:
                printf("Thank You!\n");
                break;
            default:
                printf("Invalid Choice! Enter 1 to 6.\n");
        }
    } while (choice != 6);
    return 0;
}
