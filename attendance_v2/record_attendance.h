#ifndef _ATTENDANCE_RCORD_H_
#define _ATTENDANCE_RCORD_H_
#include "main.h"

void handle_attendance(User* user, const char* operation) {
    int input_employee_id = 0;
    int found = 0;
    char line[256];

    int line_num_attendance = update_line_num_attendance(user);

    FILE* file_attendance = fopen("attendance_record.txt", "a");
    if (file_attendance == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        exit(1);
    }

    printf("\n従業員番号を入力してください: ");
    scanf("%d", &input_employee_id);

    time_t now;
    time(&now);
    struct tm* localTime = localtime(&now);
    strftime(user->timestamp, sizeof(user->timestamp), "%m/%d,%H:%M", localTime);
    fprintf(file_attendance, "%3d,%s,%4d,%2s\n", line_num_attendance, user->timestamp, input_employee_id, operation);
    fclose(file_attendance);

    if (strcmp(operation, "出勤") == 0) {
        printf("%d 出勤しました。\n", input_employee_id);
    }
    else if (strcmp(operation, "退勤") == 0) {
        printf("%d 退勤しました。\n", input_employee_id);
    }
}
#endif // _ATTENDANCE_RCORD_H_
