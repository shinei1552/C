#ifndef _MAIN_H_
#define _MAIN_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
	int employee_id;
	double employee_salary;
	char employee_name[50];
	char type[10];
	char timestamp[20];
    char line[256];
} User;


int update_line_num_attendance(User* user) {
    FILE* attendance_file = fopen("attendance_record.txt", "r");
    if (attendance_file == NULL) {
        printf("エラー：attendance_record.txtを開けませんでした。\n");
        exit(1);
    }
    char ch;
    int line_num_attendance = 1;
    while ((ch = fgetc(attendance_file)) != EOF) {
        if (ch == '\n') {
            line_num_attendance++;
        }
    }
    fclose(attendance_file);
    return line_num_attendance;
}


int update_line_num_register(User* user) {
    FILE* user_file = fopen("register_user.txt", "r");
    if (user_file == NULL) {
        printf("エラー：%sファイルを開けませんでした。\n", "register_user.txt");
        exit(1);
    }
    char ch;
    int line_num_register = 1;
    while ((ch = fgetc(user_file)) != EOF) {
        if (ch == '\n') {
            line_num_register++;
        }
    }
    fclose(user_file);
    return line_num_register;
}

#endif // _MAIN_H_
