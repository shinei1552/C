#include "salary_calculation.h"
#include "main.h"

void handle_attendance(User* user, const char* operation);
void register_user(User* user);

int main(){
    int choice = 0;
    User user;

    while (choice != 1) {
        printf("\n勤怠管理システム\n");
        printf("1. 終了\n");
        printf("2. 出勤\n");
        printf("3. 退勤\n");
        printf("4. 登録\n");
        printf("5. 給与計算\n");
        printf("\n選択番号を入力してください: ");
        scanf("%d", &choice);
        printf("\n---------------------------------------------\n ");

        switch (choice) {
        case 1:
            printf("\nプログラムを終了します。\n");
            printf("\n---------------------------------------------\n ");
            break;

        case 2:
            handle_attendance(&user, "出勤");
            printf("\n---------------------------------------------\n ");
            break;

        case 3:
            handle_attendance(&user, "退勤");
            printf("\n---------------------------------------------\n ");
            break;

        case 4:
            register_user(&user);
            printf("\n---------------------------------------------\n ");
            break;
        case 5:
            salary_calculation(&user);
            printf("\n---------------------------------------------\n ");
            break;

        default:
            printf("\n無効な選択です。\n");
            printf("\n---------------------------------------------\n ");
        }
    }
    return 0;
}

void handle_attendance(User* user, const char* operation) {
    int found = 0;
    int input_employee_id = 0;
    int distinction_employee_id = 0;
    int line_num_attendance = update_line_num_attendance(user);

    FILE* attendance_file = fopen("attendance_record.txt", "a");
    FILE* user_file = fopen("register_user.txt", "r");
    if (attendance_file == NULL || user_file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        exit(1);
    }

    printf("\n従業員番号を入力してください: ");
    scanf("%d", &input_employee_id);

    while (fscanf(user_file, "%*3d,%4d,%*lf,%*[^\n]", &distinction_employee_id) != EOF) {
        if (distinction_employee_id == input_employee_id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("エラー：その社員番号は見つかりませんでした。\n");
        return;
    }
    if (found) {
        time_t now;
        time(&now);
        struct tm* localTime = localtime(&now);
        strftime(user->timestamp, sizeof(user->timestamp), "%m/%d %H:%M", localTime);
        fprintf(attendance_file, "%3d,%s,%4d,%s\n", line_num_attendance, user->timestamp, input_employee_id, operation);

        if (strcmp(operation, "出勤") == 0) {
            printf("%d 出勤しました。\n", input_employee_id);
        }
        else if (strcmp(operation, "退勤") == 0) {
            printf("%d 退勤しました。\n", input_employee_id);
        }
        fclose(user_file);
        fclose(attendance_file);
        return;
    }
}

void register_user(User* user) {
    int input_employee_id = 0;
    int distinction_employee_id = 0;
    int found = 0;
    int line_num_register = update_line_num_register(user);

    printf("従業員番号を入力してください: ");
    scanf("%d", &input_employee_id);

    if (input_employee_id > 1000) {
        printf("エラー：無効な役職です。\n");
        return;
    }

    FILE* user_file = fopen("register_user.txt", "a+");
    if (user_file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        exit(1);
    }

    rewind(user_file);
    while (fscanf(user_file, "%*3d,%4d,%*lf,%*[^\n]", &distinction_employee_id) != EOF) {
        if (distinction_employee_id == input_employee_id) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("エラー：その社員番号は見つかりませんでした。\n");
        fclose(user_file);
        return;
    }
    if (found) {
        printf("\n新規ユーザーの登録\n");
        printf("従業員名を入力してください: ");
        scanf("%s", user->employee_name);
        printf("従業員番号を入力してください: ");
        scanf("%d", &user->employee_id);
        printf("従業員の時給を入力してください: ");
        scanf("%lf", &user->employee_salary);

        rewind(user_file);
        distinction_employee_id = 0;
        while (fscanf(user_file, "%*3d,%4d,%*lf,%*[^\n]", &distinction_employee_id) != EOF) {
            if (user->employee_id == distinction_employee_id) {
                printf("エラー：その番号は既に登録しています。\n");
                fclose(user_file);
                return;
            }
        }

        fprintf(user_file, "%3d,%4d,%.0f,%s\n", line_num_register, user->employee_id, user->employee_salary, user->employee_name);
        fclose(user_file);

        printf("登録しました。\n");
        return;
    }
}
