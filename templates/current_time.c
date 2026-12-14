#include <stdio.h>
#include <time.h>

int main() {
    // 現在時刻を取得
    time_t currentTime;
    struct tm* localTime;

    time(&currentTime);             // 現在時刻を取得
    localTime = localtime(&currentTime); // 現在時刻をローカル時刻に変換

    // 現在時刻を文字列形式で表示
    printf("現在時刻: %s", asctime(localTime));

    return 0;
}
