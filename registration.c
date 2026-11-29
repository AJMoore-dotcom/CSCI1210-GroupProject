
#include <stdio.h>
#include <string.h>
#include "student.h"

int id_duplicate(struct Student students[], int count, char id[]){
	for(int i = 0; i < count; i++){
		if(strcmp(students[i].id, id) == 0){
			return 1;
		}
	}
	return 0;
}

int check_password(struct Student students[], int ref){
	char password[50];

	printf("Please enter your password: ");

	if(scanf("%49s", password) == 1){
		if(strcmp(students[ref].password, password) == 0){
			printf("Login successful.\n");
			return 1;
		}
	}
	printf("\nIncorrect password. Please try again: ");
			return 0;

}

int new_profile(struct Student students[], int count){
	char id[100];
	char grade[100];
	int credits;
	int ch;

	if(count < 0 || count >= 100){
		printf("Student capacity reached.\n");
		return;
	}

	students[count + 1].id[0] = '\0';

	printf("Please enter your student ID: ");

	while(1){
		if(scanf("%99s", id) != 1){
		return;
		}

		if(!validate_id(id)){
		printf("Invalid ID. Please try again: ");
		continue;
		}
		else if(id_duplicate(students, count, id)){
		printf("Duplicate ID. Please try again: ");
		continue;
		}
		else{
		break;
		}
	}	

	printf("Please enter your full name: ");
	if(scanf(" %99[^\n]", students[count + 1].name) != 1){
	return 0;
	}

	printf("Please enter your major: ");
	if(scanf(" %49[^\n]", students[count + 1].major) != 1){
	return 0;
	}

	printf("Please enter your password: ");
	if(scanf("%49s", students[count + 1].password) != 1){
	return 0;
	}

	printf("Please enter your course name: ");
	if(scanf(" %49[^\n]", students[count + 1].courses[0].name) != 1){
	return 0;
	}

printf("Please enter your course credits: ");

	while(scanf("%d", &credits) != 1 || credits <= 0){
	while((ch = getchar()) != '\n' && ch != EOF){
	}

	if(ch == EOF){
	return 0;
	}

	printf("Invalid credits. Please try again: ");
	}

	students[count + 1].courses[0].credits = credits;

	printf("Please enter your course grade: ");

	while(1){
	if(scanf("%99s", grade) != 1){
	return 0;
	}

	if(validate_grade(grade)){
	break;
	}

	printf("Invalid grade. Please try again: ");
	continue;
	}

	strcpy(students[count + 1].courses[0].grade, grade);

	students[count + 1].course_count = 1;

	strcpy(students[count + 1].id, id);

	printf("Student profile successfully created.\n");
	return 1;
}

