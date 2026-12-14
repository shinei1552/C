#include <stdio.h>

int main() {
    FILE *fp;
    fp = fopen("data.csv", "w");
    if (fp == NULL) {
        printf("ファイルを開くことができません。\n");
        return 1;
    }

    // ヘッダー行を書き込む
    fprintf(fp, "月,課金,サロン代,貯金\n");

    // 支出データを入力してファイルに書き込む
    char month[12];
    int billing, salon, saving;
    for (int i = 1; i <= 12; i++) {
        printf("%d月の支出データを入力してください。\n", i);
        printf("課金: ");
        scanf("%d", &billing);
        printf("サロン代: ");
        scanf("%d", &salon);
        printf("貯金: ");
        scanf("%d", &saving);
        fprintf(fp, "%d月,%d,%d,%d\n", i, billing, salon, saving);
    }

    fclose(fp);
    printf("ファイルを書き込みました。\n");

    return 0;
}
