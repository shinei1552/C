#include <stdio.h>
#include <math.h>
#define _USE_MATH_DEFINES //数値演算定数が定義されたヘッダファイルの読み込み

FILE *fp; //FILEポインタの宣言
int main(void){
    //Step1. CSVファイルを開く
　　double x,y;
    x=2.5;
    y=sqrt(x);

    fopen_s(&fp, "exam1.csv", "w");

    //Step2. データの書き込み
    printf("x\tsqrt(x)\n");
    printf("%lf\t%lf\n", x,y); //PC画面に表示

    fprintf(fp, "x,sqrt(x)\n");
    fprintf(fp, "%lf,%lf\n", x,y); //CSVファイルに上書き保存

    //Step3. CSVファイルを閉じる
    fclose(fp);

    return 0;
}
