#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "student.h"

int id_search(struct Student students[], int count, char id[]){
	int ref;
	for(int i = 0; i < count; i++){
		if (!strcmp(students[i].id, id)){
			ref = i;
			return ref;
		}
	}
	return -1;
}

int course_search(struct Course courses[], int course_count, char course_name[]){
	int course_ref;
	for(int i = 0; i < course_count; i++){
		if (!strcmp(courses[i].name, course_name)){
			course_ref = i;
			return course_ref;
		}
	}
	return -1;

}

double calculate_gpa(struct Student students[], int ref){
	double gpa_total = 0;
	for(int i = 0; i < students[ref].course_count; i++){
		double gpa;
		if(!strcmp(students[ref].courses[i].grade, "A")){
			gpa = 4.0;
		}else if(!strcmp(students[ref].courses[i].grade, "A-")){
			gpa = 3.7;
		}else if(!strcmp(students[ref].courses[i].grade, "B+")){
			gpa = 3.3;
		}else if(!strcmp(students[ref].courses[i].grade, "B")){
			gpa = 3.0;
		}else if(!strcmp(students[ref].courses[i].grade, "B-")){
			gpa = 2.7;
		}else if(!strcmp(students[ref].courses[i].grade, "C+")){
			gpa = 2.3;
		}else if(!strcmp(students[ref].courses[i].grade, "C")){
			gpa = 2.0;
		}else if(!strcmp(students[ref].courses[i].grade, "C-")){
			gpa = 1.7;
		}else if(!strcmp(students[ref].courses[i].grade, "D+")){
			gpa = 1.3;
		}else if(!strcmp(students[ref].courses[i].grade, "D")){
			gpa = 1.0;
		}else if(!strcmp(students[ref].courses[i].grade, "D-")){
			gpa = 0.0;
		}else if(!strcmp(students[ref].courses[i].grade, "F")){
			gpa = 0.0;
		}
		gpa_total += gpa;
	}
	double avarage_gpa = gpa_total / students[ref].course_count;
	return avarage_gpa;
}

void print_record(struct Student students[], int ref, double gpa){
	printf("Student Record for ID:%s\n", students[ref].id);
	printf("Name: %s\n", students[ref].name);
	printf("Major %s\n", students[ref].major);
    printf("GPA: %.2f\n", gpa);
	for(int i = 0; i < students[ref].course_count; i++){
		printf("Course %d information:\n", i);
		printf("Course name: %s\n", students[ref].courses[i].name);
		printf("Course credits: %d\n", students[ref].courses[i].credits);
		printf("Course grade: %s\n", students[ref].courses[i].grade);
	}
}
void update_profile(struct Student students[], int count, int ref){
	int answer;
	printf("Do you want to update your profile?\n");
	printf("(1) Yes (2) No\n");
	while (scanf("%d", &answer) != 1 || (answer != 1 && answer != 2)){
		printf("Invalid input, please enter either 1 or 2\n");
		continue;
	}
	if (answer == 2){
		return;
	}
	while (answer != 0){
		printf("What would you like to edit?\n");
		printf("(1) Name, (2) ID, (3) Password, (4) Major, (5) Course Information, (0) Cancel\n");
		while (scanf("%d", &answer) != 1 || answer < 0 || answer > 5){
			printf("Please enter a number between 0 and 5: ");

            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            if (ch == EOF)
            {
                return;
            }
		}
		if (answer == 0){
			return;
		}
		if (answer == 1){
			printf("Please enter new name: ");
			scanf(" %99[^\n]", students[ref].name);
		}
		if (answer == 2){

            char temp_id[10];

			printf("Please enter new ID: ");

			while (1)
            {
                if (scanf("%9s", temp_id) != 1)
                {
                    return;
                }
                if (!validate_id(temp_id))
                {
                    printf("Invalid ID. Try again: ");
                    continue;
                }

                int existing = id_search(students, count, temp_id);

                if (existing != -1 && existing != ref)
                {
                    printf("Duplicate ID. Try again: ");
                    continue;
                }

                strcpy(students[ref].id, temp_id);
                break;
            }
        }

		if (answer == 3){
			printf("Please enter a new password: ");
			scanf("%39s", students[ref].password);
		}
		if (answer == 4){
			printf("Please enter a new major: ");
			scanf("%39s", students[ref].major);
		}
		if (answer == 5){
			int course_answer;
			printf("Would you like to edit your course?\n");
			printf("(1) Yes  (2) No");
			while (scanf("%d", &course_answer) != 1 || (course_answer != 1 && course_answer != 2)){
				printf("Please enter 1 or 2");
				continue;
			}

			if (course_answer == 1){
				int edit_choice;

				printf("\nPlease enter what you would like to change:\n");
			       	printf("(1) Name (2) Credits (3) Grade\n");
				while (scanf("%d", &edit_choice) != 1 || edit_choice < 1 || edit_choice > 3){
					printf("\nInvalid answer, please enter a number between 1 and 3: ");

                    int ch;
                    while((ch = getchar()) != '\n' && ch != EOF)
                    {
                    }

                    if (ch == EOF)
                    {
                        return;
                    }
                }
				if (edit_choice == 1){
					printf("\nPlease enter a new name: ");
					scanf(" %49[^\n]", students[ref].courses[0].name);
				}
				if (edit_choice == 2){
					int credits;

                    printf("\nPlease enter new amount of credits: ");

                    while(scanf("%d", &credits) != 1 || credits <= 0)
                    {
                        printf("Invalid credits. Enter a postiive number: ");

                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF)
                        {
                        }

                        if (ch == EOF)
                        {
                            return;
                        }
                    }

                    students[ref].courses[0].credits = credits;
                }
				if (edit_choice == 3){
					
                    char temp_grade[3];

                    printf("\nPlease enter new grade: ");

                    while (1)
                    {
                        if (scanf("%2s", temp_grade) != 1)
                        {
                            return;
                        }

                        if (validate_grade(temp_grade))
                        {
                            break;
                        }
                        printf("Invalid grade. Please try again: ");
                    }
                    strcpy(students[ref].courses[0].grade, temp_grade);
				}
		}
        }
		printf("Would you like to make more edits?\n");
		printf("(1) Yes (2) No");
		while (scanf("%d", &answer) != 1 || (answer != 1 && answer != 2))
{
    printf("Invalid input. Enter 1 or 2: ");
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    if (ch == EOF)
    {
        return;
    }
}

if (answer == 2)
{
    printf("Goodbye.\n");
    return;
}
}
}
