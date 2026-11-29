int main(void){
	struct Student students[100];
	int count = load_students(students);
	if (count == -1){
		printf("Error loading students\n");
		return 1;
	}
	
	char id[10];
	printf("Please enter ID: ");
	if (scanf("%9s", id) validate_id(id)){
		printf("Invalid ID\n");
		return 1;
	}
	int ref = id_search(students, count, id);
	if (ref == -1){
		if (!new_profile(students, count)){
			clear(students, count);
		}
		return 0;
	}
	if(!check_password(students, ref)){
		return 1;
	}
	int gpa == calculate_gpa(students, ref);
	print_record(students, ref, gpa);
	update_profile(students, count, ref);
	save_students(students, count);
	clear(students);
}
