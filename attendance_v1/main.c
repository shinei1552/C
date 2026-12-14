#include "attendance_record.h"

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
            break;

        case 2:
            check_in(&user);
            break;

        case 3:
            check_out(&user);
            break;

        case 4:

            break;
        case 5:

            break;

        default:
            printf("\n無効な選択です。\n");
        }
    }
    return 0;
}
