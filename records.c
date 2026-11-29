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
		if(!strcmp(students[ref].courses[i].gpa, "A")){
			gpa = 4.0;
		}else if(!strcmp(students[ref].courses[i].gpa, "A-")){
			gpa = 3.7;
		}else if(!strcmp(students[ref].courses[i].gpa, "B+")){
			gpa = 3.3;
		}else if(!strcmp(students[ref].courses[i].gpa, "B")){
			gpa = 3.0;
		}else if(!strcmp(students[ref].courses[i].gpa, "B-")){
			gpa = 2.7;
		}else if(!strcmp(students[ref].courses[i].gpa, "C+")){
			gpa = 2.3;
		}else if(!strcmp(students[ref].courses[i].gpa, "C")){
			gpa = 2.0;
		}else if(!strcmp(students[ref].courses[i].gpa, "C-")){
			gpa = 1.7;
		}else if(!strcmp(students[ref].courses[i].gpa, "D+")){
			gpa = 1.3;
		}else if(!strcmp(students[ref].courses[i].gpa, "D")){
			gpa = 1.0;
		}else if(!strcmp(students[ref].courses[i].gpa, "D-")){
			gpa = 0.0;
		}else if(!strcmp(students[ref].courses[i].gpa, "F")){
			gpa = 0.0
		}
		total_gpa += gpa;
	}
	double avarage_gpa = total_gpa / students[ref].course_count;
	return avarage_gpa;
}

void print_record(struct Student students[], int ref, double gpa){
	printf("Student Record for ID:%s\n", students[ref].id);
	printf("Name: %s\n", students[ref].name);
	printf("Major %s\n", students[ref].major);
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
	while (scanf("%d", &answer) != 1 || answer != 1 || answer != 2){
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
			printf("Please enter a number between 0 and 5\n");
			continue;
		}
		if (answer == 0){
			continue;
		}
		if (answer == 1){
			printf("Please enter new name: ");
			scanf("%99s", student[ref].name);
		}
		if (answer == 2){
			printf("Please enter new ID: ");
			int temp_id;
			while (scanf("%9s", temp_id), !validate_id(students[ref].id) || !duplicate_id(students, count, temp_id)){
				if (!validate_id(students[ref].id)){
					printf("\n Invalid ID, please enter a valid ID: ");
					continue;
				}else {
					printf("\n Duplicate ID, please enter a unique ID: ");	
					continue;
				}
			}
			strcpy(students[ref].id, temp_id);
			printf("\n");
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
			printf("Would you like to add a course or change a course?\n");
			printf("(1) Add a course (2) Change a course");
			while (scanf("%d", &course_answer) != 1 || course_answer != 1 || course_answer != 2){
				printf("Please enter 1 or 2");
				continue;
			}
			if (course_answer == 1){
				printf("Please enter new course name: ");
				scanf("%49s", students[ref].courses[course_count + 1].name);
				printf("\nPlease enter new course credits: ");
				scanf("%d", &students[ref].courses[course_count + 1].credits);
				printf("\nPlease enter new course grade: ");
				char temp_grade[3];
				while(scanf("%2s", temp_grade) != 1 || !validate_grade(temp_grade)){
					printf("\nInvalid grade please enter a valid grade: ");
					continue;
				}
				temp_grade = students[ref].courses[course_count + 1].grade;
				printf("\n");
				students[ref].course_count ++;
			}
			if (course_answer == 2){
				char course_name[50];
				printf("Please enter the name of the course you want to find: ");
				int course_ref;
				while (scanf("%39s", course_name) course_search(student[ref].courses, student[ref].course_count, course_name)  == -1){
					printf("\nInvalid course name, please enter correct course name");
					continue;
				}
				course_ref = course_search(student[ref].courses, student[ref].course_count, course_name);
				printf("\nPlease enter what you would like to change:\n");
			       	print("(1) Name (2) Credits (3) Grade\n");
				while (scanf("%d", course_answer) != 1, course_answer < 1 || course_answer > 3){
					printf("\nInvalid answer, please enter a number between 1 and 3: ");
					continue;
				}
				if (course_answer == 1){
					printf("\nPlease enter a new name: ");
					scanf("%39s", students[ref].courses[course_ref].name);
				}
				if (course_answer == 2){
					printf("\nPlease enter new amount of credits: ");
					scanf("%d", students[ref].courses[course_ref].credits);
				}
				if (course_answer == 3){
					printf("\nPlease enter new grade: ");
					char temp_grade[3];
					while(scanf("%2s", temp_grade) != 1 || !validate_grade(temp_grade)){
						printf("\nInvalid grade please enter a valid grade: ");
						continue;
					}
					temp_grade = students[ref].courses[course_ref].grade;
				}
		}
		printf("Would you like to make more edits?\n");
		printf("(1) Yes (2) No");
		while (scanf("%d", &answer) != 1 || answer != 1 || answer != 2){
			printf("Invalid input, please enter either 1 or 2\n");
			continue;
		}
		if (answer == 1) continue;
		if (answer == 2) {
			printf("Goodbye \n");
			return;
		}
	}
	printf("Goodbye \n");
	return;
}

