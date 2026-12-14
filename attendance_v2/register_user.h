#ifndef _REGISTER_USER_H_
#define _REGISTER_USER_H_
#include "main.h"

void register_user(User* user) {
    char line[256];
    int found = 0;
    int input_employee_id = 0;
    int line_num_register = update_line_num_register(user);

    FILE *user_file = fopen("register_user.txt", "a+");
    if (user_file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        exit(1);
    }

    printf("従業員番号を入力してください: ");
    scanf("%d", &input_employee_id);

    rewind(user_file);
    while (fgets(line, sizeof(line), user_file) != NULL) {
        sscanf(line, "%*d,%4d,%*f,%*s", &user.employee_id);
        if (user.employee_id == input_employee_id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("エラー：その社員番号は見つかりませんでした。\n");
        fclose(user_file);
        return;
    }

    if (input_employee_id > 1000) {
        printf("エラー：無効な役職です。\n");
        fclose(user_file);
        return;
    }

    printf("\n新規ユーザーの登録\n");
    printf("従業員名を入力してください: ");
    scanf("%s", user->employee_name);
    printf("従業員番号を入力してください: ");
    scanf("%d", &user->employee_id);
    printf("従業員の時給を入力してください: ");
    scanf("%lf", &user->employee_salary);

    fprintf(user_file, "%3d,%4d,%.0f,%s\n", line_num_register, user->employee_id, user->employee_salary, user->employee_name);
    fclose(user_file);

    printf("登録しました。\n");
    return;
}
#endif // _REGISTER_USER_H_
