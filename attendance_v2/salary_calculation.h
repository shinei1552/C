#ifndef _SALARY_CALCULATION_H_
#define _SALARY_CALCULATION_H_

#include "main.h"

#define MAX_RECORDS 100

int load_attendance_records(User records[]) {
    FILE* attendance_file = fopen("attendance_record.txt", "r");
    if (attendance_file == NULL) {
        printf("ファイルを開くことができませんでした");
        exit(1);
    }
    char line[256];
    int count = 0;
    rewind(attendance_file);
    while (fgets(line, sizeof(line), attendance_file) != NULL) {
        sscanf(line, "%*3d,%*s %[^,],%4d,%[^\n]", &records[count].timestamp, &records[count].employee_id, &records[count].type);
        count++;
    }
    fclose(attendance_file);
    return count;
}

int load_user_records(User users[]) {
    FILE* user_file = fopen("register_user.txt", "r");
    if (user_file == NULL) {
        printf("ファイルを開くことができませんでした");
        exit(1);
    }
    char line[256];
    int count = 0;
    rewind(user_file);
    while (fgets(line, sizeof(line), user_file) != NULL) {
        sscanf(line, "%*3d,%4d,%lf,%[^\n]", &users[count].employee_id, &users[count].employee_salary, users[count].employee_name);
        count++;
    }
    fclose(user_file);
    return count;
}

double calculate_difference_in_hours(const char* start_time, const char* end_time) {
    int start_hour, start_minute, end_hour, end_minute;
    sscanf(start_time, "%d:%d", &start_hour, &start_minute);
    sscanf(end_time, "%d:%d", &end_hour, &end_minute);

    double start = start_hour + start_minute / 60.0;
    double end = end_hour + end_minute / 60.0;
    return end - start;
}

double calculate_total_hours_worked(User records[], int num_records, int employeeID) {
    double total_hours = 0.0;
    int mood = -1;

    for (int i = 0; i < num_records; i++) {
        if (records[i].employee_id == employeeID) {
            if (strcmp(records[i].type, "出勤") == 0) {
                mood = i;
            }
            else if (strcmp(records[i].type, "退勤") == 0) {
                total_hours += calculate_difference_in_hours(records[mood].timestamp, records[i].timestamp);
                mood = -1;
            }
        }
    }
    return total_hours;
}

void salary_calculation(User* user) {
    User attendance_records[MAX_RECORDS];
    User user_records[MAX_RECORDS];
    int num_attendance_records = load_attendance_records(attendance_records);
    int num_user_records = load_user_records(user_records);
    int input_employee_id = 0;

    printf("確認したい社員番号を入力してください: ");
    scanf("%d", &input_employee_id);

    if (input_employee_id > 1000) {
        printf("エラー：無効な役職です。\n");
        return;
    }

    double total_hours_worked = calculate_total_hours_worked(attendance_records, num_attendance_records, input_employee_id);
    double employee_salary = 0.0;
    char employee_name[50] = "";
    for (int i = 0; i < num_user_records; i++) {
        if (user_records[i].employee_id == input_employee_id) {
            employee_salary = user_records[i].employee_salary;
            strcpy(employee_name, user_records[i].employee_name);
            break;
        }
    }

    double salary = total_hours_worked * employee_salary;
    printf("社員名: %s\n", employee_name);
    printf("給与: %.2f\n", salary);
    return;
}

#endif // _SALARY_CALCULATION_H_

