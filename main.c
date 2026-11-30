
#include <stdio.h>
#include "student.h"

int main(void)
{
    struct Student students[100];

    int count = load_students(students);

    if (count == -1)
    {
        printf("Error loading students.\n");
        return 1;
    }

    char id[10];

    printf("Please enter ID: ");

    if (scanf("%9s", id) != 1 || !validate_id(id))
    {
        printf("Invalid ID.\n");
        return 1;
    }

    int ref = id_search(students, count, id);

    if (ref == -1)
    {
        printf("Student not found.\n");

        if (new_profile(students, count) == 1)
        {
            count++;

            if (save_students(students, count) == 1)
            {
                printf("New student saved successfully.\n");
            }
            else
            {
                printf("Error saving new student.\n");
                return 1;
            }
        }
        else
        {
            printf("Registration unsuccessful.\n");
            return 1;
        }

        return 0;
    }

    if (check_password(students, ref) == 0)
    {
        printf("Login failed.\n");
        return 1;
    }

    double gpa = calculate_gpa(students, ref);

    print_record(students, ref, gpa);

    update_profile(students, count, ref);

    if (save_students(students, count) == 0)
    {
        printf("Error saving updated records.\n");
        return 1;
    }

    printf("Student records saved successfully.\n");

    return 0;
}
