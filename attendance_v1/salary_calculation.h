#ifndef _SALARY_CALCULATION_H_
#define _SALARY_CALCULATION_H_

#include "main.h"

#define MAX_RECORDS 100

// 出勤記録の読み込み関数
int load_attendance_records(User records[]) {
    FILE* file = fopen("attendance_record.txt", "r");
    if (file == NULL) {
        perror("ファイルを開くことができませんでした");
        return 0;
    }

    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%*d, %*s %[^,],%d,%[^,]",  &records[count].timestamp, &records[count].employeeID, &records[count].type);
        count++;
    }
    fclose(file);
    return count;
}

// ユーザー記録の読み込み関数
int load_user_records(User users[]) {
    FILE* file = fopen("register_user.txt", "r");
    if (file == NULL) {
        perror("ファイルを開くことができませんでした");
        return 0;
    }
    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%*d, %[^,],%d,%lf", users[count].employee_name, &users[count].employeeID, &users[count].employee_salary);
        count++;
    }
    fclose(file);
    return count;
}

// 時刻差分計算関数
double calculate_difference_in_hours(const char* start_time, const char* end_time) {
    int start_hour, start_minute, end_hour, end_minute;
    sscanf(start_time, "%d:%d", &start_hour, &start_minute);
    sscanf(end_time, "%d:%d", &end_hour, &end_minute);
    double start = start_hour + start_minute / 60.0;
    double end = end_hour + end_minute / 60.0;
    return end - start;
}
// 労働時間の計算関数
double calculateHoursWorked(User records[], int num_records) {
    double total_hours = 0.0;
    for (int i = 0; i < num_records; i += 2) {
        if (i + 1 < num_records) {
            total_hours += calculate_difference_in_hours(records[i].timestamp, records[i + 1].timestamp);
        }
    }
    return total_hours;
}

void salary_calculation(User* user) {
    User attendance_records[MAX_RECORDS];
    User user_records[MAX_RECORDS];
    int num_attendance_records = load_attendance_records(attendance_records);
    int num_user_records = load_user_records(user_records);
    int input_employeeID;
    printf("確認したい社員番号を入力してください: ");
    scanf("%d", &input_employeeID);
    double total_hours_worked = 0.0;
    for (int i = 0; i < num_attendance_records; i++) {
        if (attendance_records[i].employeeID == input_employeeID && strcmp(attendance_records[i].type, "出勤\n") == 0) {
            for (int j = i + 1; j < num_attendance_records; j++) {
                if (attendance_records[j].employeeID == input_employeeID && strcmp(attendance_records[j].type, "退勤\n") == 0) {
                    total_hours_worked += calculate_difference_in_hours(attendance_records[i].timestamp, attendance_records[j].timestamp);
                    break;
                }
            }
        }
    }
    double employee_salary = 0.0;
    char employee_name[50] = "";
    for (int i = 0; i < num_user_records; i++) {
        if (user_records[i].employeeID == input_employeeID) {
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
