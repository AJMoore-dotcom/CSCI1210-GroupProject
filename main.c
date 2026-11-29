int main(void){
	struct Student students[];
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
	int ref = id_search(students, count, id)	

}
