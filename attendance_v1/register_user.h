#ifndef _REGISTER_USER_H_
#define _REGISTER_USER_H_
#include "main.h"

void update_line_num_register(User* user) {
    FILE* file = fopen("register_user.txt", "r");
    if (file == NULL) {
        printf("エラー：%sファイルを開けませんでした。\n");
        return;
    }
    char ch;
    user->line_num_register = 1;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            user->line_num_register++;
        }
    }
    fclose(file);
}

void input_user(User* user) {
    update_line_num_register(user);

    printf("\n新規ユーザーの登録\n");
    printf("従業員名を入力してください: ");
    scanf("%s", user->name);
    printf("従業員番号を入力してください: ");
    scanf("%5d", &user->employeeID);
    printf("従業員の時給を入力してください: ");
    scanf("%5d", &user->salary);

    FILE* user_file = fopen("register_user.txt", "a");
    if (user_file == NULL) {
        printf("エラー：ファイルを開けませんでした。\n");
        return;
    }
    fprintf(user_file, "%d, %s, %4d, ￥%d\n", user->line_num_register, user->name, user->employeeID, user->salary);
    fclose(user_file);

    printf("%s さんを登録しました。\n", user->name);

    user->line_num_register++;
}

void register_user(User* user) {
    printf("従業員番号を入力してください: ");
    scanf("%d", &user->employeeID);

    if (user->employeeID < 1000) {
        input_user(user);
    }
    else {
        printf("エラー：無効な役職です。\n");
    }
}
#endif // _REGISTER_USER_H_
