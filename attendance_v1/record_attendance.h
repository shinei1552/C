#ifndef _ATTENDANCE_RCORD_H_
#define _ATTENDANCE_RCORD_H_
#include "main.h"

void update_line_num_attendance(User* user) {
    FILE* file = fopen("attendance_record.txt", "r");
    if (file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        return;
    }
    char ch;
    user->line_num_attendance = 1;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            user->line_num_attendance++;
        }
    }
    fclose(file);
}

void check_in(User* user) {
    int employeeID = 0;
    int found = 0;
    int retry_count = 3;
    char line[256];

    update_line_num_attendance(user);

    FILE* user_file = fopen("register_user.txt", "r");
    if (user_file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        return;
    }
    while (retry_count > 0 && !found) {
        printf("\n従業員番号を入力してください: ");
        scanf("%d", &employeeID);

        while (fgets(line, sizeof(line), user_file) != NULL) {
            if (sscanf(line, "%*d, %[^,], %d, %*s", &user->name, &user->employeeID) == 2) {
                if (employeeID == user->employeeID) {
                    found = 1;
                    fclose(user_file);
                    break;
                }
            }
        }
        if (!found) {
            printf("エラー：従業員番号が見つかりませんでした。\n");
            retry_count--;
            if (retry_count == 0) {
                printf("入力回数が上限に達しました。処理を中止します。\n");
                fclose(user_file);
                return;
            }
            printf("残り %d 回入力できます。\n", retry_count);
        }
    }

    if (found) {
        FILE* file = fopen("attendance_record.txt", "a");
        if (file == NULL) {
            printf("エラー：ファイル attendance_1record.txt を開けませんでした。\n");
            return;
        }
        time_t now;
        time(&now);
        struct tm* localTime = localtime(&now);
        strftime(user->timestamp_in, sizeof(user->timestamp_in), "%m/%d %H:%M", localTime);
        fprintf(file, "%d, %s, %4d, 出勤\n", user->line_num_attendance, user->timestamp_in, user->employeeID);
        fclose(file);

        printf("%s 出勤しました。\n", user->name);
    }
}


void check_out(User* user) {
    int employeeID = 0;
    int found = 0;
    int retry_count = 3;
    char line[256];

    update_line_num_attendance(user);

    FILE* user_file = fopen("register_user.txt", "r");
    if (user_file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        return;
    }
    while (retry_count > 0 && !found) {
        printf("\n従業員番号を入力してください: ");
        scanf("%d", &employeeID);

        while (fgets(line, sizeof(line), user_file) != NULL) {
            if (sscanf(line, "%*d, %[^,], %d, %*s", &user->name, &user->employeeID) == 2) {
                if (employeeID == user->employeeID) {
                    found = 1;
                    fclose(user_file);
                    break;
                }
            }
        }
        if (!found) {
            printf("エラー：従業員番号が見つかりませんでした。\n");
            retry_count--;
            if (retry_count == 0) {
                printf("入力回数が上限に達しました。処理を中止します。\n");
                fclose(user_file);
                return;
            }
            printf("残り %d 回入力できます。\n", retry_count);
        }
    }


    FILE* file = fopen("attendance_record.txt", "r");
    if (file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%*d, %*s %s, %*d, %*s", &user->timestamp_in) == 1) {
            break;
        }
    }
    time_t now;
    time(&now);
    struct tm* localTime = localtime(&now);
    strftime(user->timestamp_out, sizeof(user->timestamp_out), "%m/%d %H:%M", localTime);

    int in_hour, in_minute;
    int out_hour, out_minute;
    sscanf(user->timestamp_in, "%d:%d", &in_hour, &in_minute);
    sscanf(user->timestamp_out, "%d:%d", &out_hour, &out_minute);

    int in_total_minutes = in_hour * 60 + in_minute;
    int out_total_minutes = out_hour * 60 + out_minute;
    int total_minutes = out_total_minutes - in_total_minutes;

    int hours = total_minutes / 60;
    int minutes = total_minutes % 60;

    printf("勤怠時間: %d時間 %d分\n", hours, minutes);

    struct tm tm_in, tm_out;
    strftime(user->timestamp_in, sizeof(user->timestamp_in), "%m/%d %H:%M", &tm_in);
    time_t in_time = mktime(&tm_in);
    time_t out_time = mktime(localTime);

    double attendance_hours = difftime(out_time, in_time) / 3600.0;

    fprintf(file, "%d, %4d, %s, %.2f時間, 退勤\n", user->line_num_attendance, user->employeeID, user->timestamp_out, attendance_hours);
    fclose(file);

    printf("%s 退勤しました。\n", user->name);
}
#endif // _ATTENDANCE_RCORD_H_
