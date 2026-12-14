#include <stdio.h>

int main() {
    FILE *fp; // ファイルポインタの宣言

    // ファイルを書き込みモードで開く (もし存在しない場合は作成される)
    fp = fopen("example.txt", "w");

    // ファイルが正しく開かれたかどうかを確認する
    if (fp == NULL) {
        printf("ファイルを開くことができませんでした。\n");
        return 1;
    }

    // ファイルを閉じる
    fclose(fp);

    return 0;
}
