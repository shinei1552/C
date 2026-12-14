#include<stdio.h>

int write_worktime(char* datetime, char* name, char status) {
	FILE* fp = fopen("test.txt", "w");
	fprintf(fp, "%s\t%s\t%c", datetime, name, status);

	return 0;
}


int main() {
	char line[] = "20240329101001\tMasumori\tS";
	char decode_format[] = "%s\t%s\t%c";
	char datetime[14] = "2000010100000";
	char name[32] = "";
	char action = ' ';

	// int succcess = write_worktime("20240411101001","Masumori",'S');

	FILE* fp = fopen("test.txt", "r");
	char readline[256] = "";
	while (fgets (readline, 256, fp) != NULL) {
		sscanf(readline, decode_format, &datetime, &name, &action);
		printf("datetime: %s\n", datetime);
		printf ("name: %s\n", name);
		printf ("action: %c\t", action);
	}

return 0;
}
