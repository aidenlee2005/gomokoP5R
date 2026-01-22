#include<iostream>
#include<stdlib.h>
#include<iomanip>
using namespace std;
extern int checkerboard[24][24];
extern int score[24][24];
extern int x_best;
extern int y_best;

bool ifWin(int x, int y) {  //当前位置下棋后，是否获胜
    int Flag = 0;
    //竖直方向是否有五连：
    for (int i = -4; i <= 0; i++) {
        int flag1 = 1;
        for (int j = 0; j <= 4; j++) {
            if (checkerboard[x + 4 + i + j][y + 4] != checkerboard[x + 4][y + 4]) {
                flag1 = 0;
                break;
            }
        }
        if (flag1) {
            Flag = 1;
            return 1;
        }
    }
    //水平方向是否有五连
    for (int i = -4; i <= 0; i++) {
        int flag2 = 1;
        for (int j = 0; j <= 4; j++) {
            if (checkerboard[x + 4][y + 4 + i + j] != checkerboard[x + 4][y + 4]) {
                flag2 = 0;
                break;
            }
        }
        if (flag2) {
            Flag = 1;
            return 1;
        }
    }
    //左斜方向是否有五连
    for (int i = -4; i <= 0; i++) {
        int flag3 = 1;
        for (int j = 0; j <= 4; j++) {
            if (checkerboard[x + 4 + i + j][y + 4 + i + j] != checkerboard[x + 4][y + 4]) {
                flag3 = 0;
                break;
            }
        }
        if (flag3) {
            Flag = 1;
            return 1;
        }
    }
    //右斜方向是否有五连
    for (int i = -4; i <= 0; i++) {
        int flag4 = 1;
        for (int j = 0; j <= 4; j++) {
            if (checkerboard[x + 4 - i - j][y + 4 + i + j] != checkerboard[x + 4][y + 4]) {
                flag4 = 0;
                break;
            }
        }
        if (flag4) {
            Flag = 1;
            return 1;
        }
    }
    if (Flag == 0) {
        return 0;
    }
    return 0;
}

bool ifOccupy(int x, int y) {  //当前位置是否被占据
    return (checkerboard[x + 4][y + 4] != 2);
}

bool ifDoubleThree(int x, int y) { //当前位置下黑棋后，是否有三三禁手的违规
    // int times = 0;
    // if (checkerboard[x+3][y+4] == 0 && checkerboard[x+2][y+4] == 0 && checkerboard[x+1][y+4] == 2 && checkerboard[x+5][y+4] == 2)  times++;
    // else if (checkerboard[x+3][y+4] == 0 && checkerboard[x+5][y+4] == 0 && checkerboard[x+2][y+4] == 2 && checkerboard[x+6][y+4] == 2)  times++;
    // else if (checkerboard[x+5][y+4] == 0 && checkerboard[x+6][y+4] == 0 && checkerboard[x+3][y+4] == 2 && checkerboard[x+7][y+4] == 2)  times++;

    // if (checkerboard[x+4][y+3] == 0 && checkerboard[x+4][y+2] == 0 && checkerboard[x+4][y+1] == 2 && checkerboard[x+4][y+5] == 2)  times++;
    // else if (checkerboard[x+4][y+3] == 0 && checkerboard[x+4][y+5] == 0 && checkerboard[x+4][y+2] == 2 && checkerboard[x+4][y+6] == 2)  times++;
    // else if (checkerboard[x+4][y+5] == 0 && checkerboard[x+4][y+6] == 0 && checkerboard[x+4][y+3] == 2 && checkerboard[x+4][y+7] == 2)  times++;

    // if (checkerboard[x+2][y+2] == 0 && checkerboard[x+3][y+3] == 0 && checkerboard[x+1][y+1] == 2 && checkerboard[x+5][y+5] == 2)  times++;
    // else if (checkerboard[x+3][y+3] == 0 && checkerboard[x+5][y+5] == 0 && checkerboard[x+2][y+2] == 2 && checkerboard[x+6][y+6] == 2)  times++;
    // else if (checkerboard[x+5][y+5] == 0 && checkerboard[x+6][y+6] == 0 && checkerboard[x+3][y+3] == 2 && checkerboard[x+7][y+7] == 2)  times++;

    // if (checkerboard[x+6][y+2] == 0 && checkerboard[x+5][y+3] == 0 && checkerboard[x+7][y+1] == 2 && checkerboard[x+3][y+5] == 2)  times++;
    // else if (checkerboard[x+5][y+3] == 0 && checkerboard[x+3][y+5] == 0 && checkerboard[x+6][y+2] == 2 && checkerboard[x+2][y+6] == 2)  times++;
    // else if (checkerboard[x+3][y+5] == 0 && checkerboard[x+2][y+6] == 0 && checkerboard[x+5][y+3] == 2 && checkerboard[x+1][y+7] == 2)  times++;

    // if (times>=2){
    //     return 1;
    // }
    // else{
    //     return 0;
    // }
    int sum = 0;
    int temp = 0;
    int temp1 = 2;
    x += 4;
    y += 4;
    if (y >= 2 && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp && checkerboard[x][y + 3] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp1 && checkerboard[x][y + 3] == temp
        && checkerboard[x][y + 4] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp1
        && checkerboard[x][y + 2] == temp && checkerboard[x][y + 3] == temp
        && checkerboard[x][y + 4] == temp1)
        sum++;

    if (y >= 3 && checkerboard[x][y - 2] == temp1 && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp && checkerboard[x][y + 2] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x][y - 2] == temp1 && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp1 && checkerboard[x][y + 2] == temp
        && checkerboard[x][y + 3] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x][y - 3] == temp1 && checkerboard[x][y - 2] == temp
        && checkerboard[x][y - 1] == temp && checkerboard[x][y + 1] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x][y - 3] == temp1 && checkerboard[x][y - 2] == temp
        && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x][y - 4] == temp1 && checkerboard[x][y - 3] == temp
        && checkerboard[x][y - 2] == temp && checkerboard[x][y - 1] == temp1
        && checkerboard[x][y + 1] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x][y - 4] == temp1 && checkerboard[x][y - 3] == temp
        && checkerboard[x][y - 2] == temp1 && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp1)
        sum++;

    //���Ļ���
    if (x >= 2 && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp && checkerboard[x + 3][y] == temp1)
        sum++;
    if (x >= 2 && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp1 && checkerboard[x + 3][y] == temp
        && checkerboard[x + 4][y] == temp1)
        sum++;
    if (x >= 2 && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp1
        && checkerboard[x + 2][y] == temp && checkerboard[x + 3][y] == temp
        && checkerboard[x + 4][y] == temp1)
        sum++;

    if (x >= 3 && checkerboard[x - 2][y] == temp1 && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp && checkerboard[x + 2][y] == temp1)
        sum++;
    if (x >= 3 && checkerboard[x - 2][y] == temp1 && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp1 && checkerboard[x + 2][y] == temp
        && checkerboard[x + 3][y] == temp1)
        sum++;
    if (x >= 4 && checkerboard[x - 3][y] == temp1 && checkerboard[x - 2][y] == temp
        && checkerboard[x - 1][y] == temp && checkerboard[x + 1][y] == temp1)
        sum++;
    if (x >= 4 && checkerboard[x - 3][y] == temp1 && checkerboard[x - 2][y] == temp
        && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp1)
        sum++;
    if (x >= 5 && checkerboard[x - 4][y] == temp1 && checkerboard[x - 3][y] == temp
        && checkerboard[x - 2][y] == temp && checkerboard[x - 1][y] == temp1
        && checkerboard[x + 1][y] == temp1)
        sum++;
    if (x >= 5 && checkerboard[x - 4][y] == temp1 && checkerboard[x - 3][y] == temp
        && checkerboard[x - 2][y] == temp1 && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp1)
        sum++;
    //���Խ��߻���
    if (y >= 2 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp &&
        x >= 2 && checkerboard[x + 2][y + 2] == temp && checkerboard[x + 3][y + 3] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp &&
        x >= 2 && checkerboard[x + 2][y + 2] == temp1 && checkerboard[x + 3][y + 3] == temp
        && checkerboard[x + 4][y + 4] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp1 &&
        x >= 2 && checkerboard[x + 2][y + 2] == temp && checkerboard[x + 3][y + 3] == temp
        && checkerboard[x + 4][y + 4] == temp1)
        sum++;

    if (y >= 3 && checkerboard[x - 2][y - 2] == temp1 && checkerboard[x - 1][y - 1] == temp &&
        x >= 3 && checkerboard[x + 1][y + 1] == temp && checkerboard[x + 2][y + 2] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x - 2][y - 2] == temp1 && checkerboard[x - 1][y - 1] == temp &&
        x >= 3 && checkerboard[x + 1][y + 1] == temp1 && checkerboard[x + 2][y + 2] == temp
        && checkerboard[x + 3][y + 3] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x - 3][y - 3] == temp1 && checkerboard[x - 2][y - 2] == temp &&
        x >= 4 && checkerboard[x - 1][y - 1] == temp && checkerboard[x + 1][y + 1] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x - 3][y - 3] == temp1 && checkerboard[x - 2][y - 2] == temp &&
        x >= 4 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp
        && checkerboard[x + 2][y + 2] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x - 4][y - 4] == temp1 && checkerboard[x - 3][y - 3] == temp &&
        x >= 5 && checkerboard[x - 2][y - 2] == temp && checkerboard[x - 1][y - 1] == temp1
        && checkerboard[x + 1][y + 1] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x - 4][y - 4] == temp1 && checkerboard[x - 3][y - 3] == temp &&
        x >= 5 && checkerboard[x - 2][y - 2] == temp1 && checkerboard[x - 1][y - 1] == temp
        && checkerboard[x + 1][y + 1] == temp1)
        sum++;
    //���Խ��߻���
    if (y >= 2 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp &&
        x >= 4 && checkerboard[x - 2][y + 2] == temp && checkerboard[x - 3][y + 3] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp &&
        x >= 5 && checkerboard[x - 2][y + 2] == temp1 && checkerboard[x - 3][y + 3] == temp
        && checkerboard[x - 4][y + 4] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp1 &&
        x >= 5 && checkerboard[x - 2][y + 2] == temp && checkerboard[x - 3][y + 3] == temp
        && checkerboard[x - 4][y + 4] == temp1)
        sum++;

    if (y >= 3 && checkerboard[x + 2][y - 2] == temp1 && checkerboard[x + 1][y - 1] == temp &&
        x >= 3 && checkerboard[x - 1][y + 1] == temp && checkerboard[x - 2][y + 2] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x + 2][y - 2] == temp1 && checkerboard[x + 1][y - 1] == temp &&
        x >= 4 && checkerboard[x - 1][y + 1] == temp1 && checkerboard[x - 2][y + 2] == temp
        && checkerboard[x - 3][y + 3] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x + 3][y - 3] == temp1 && checkerboard[x + 2][y - 2] == temp &&
        x >= 2 && checkerboard[x + 1][y - 1] == temp && checkerboard[x - 1][y + 1] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x + 3][y - 3] == temp1 && checkerboard[x + 2][y - 2] == temp &&
        x >= 3 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp
        && checkerboard[x - 2][y + 2] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x + 4][y - 4] == temp1 && checkerboard[x + 3][y - 3] == temp &&
        x >= 2 && checkerboard[x + 2][y - 2] == temp && checkerboard[x + 1][y - 1] == temp1
        && checkerboard[x - 1][y + 1] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x + 4][y - 4] == temp1 && checkerboard[x + 3][y - 3] == temp &&
        x >= 2 && checkerboard[x + 2][y - 2] == temp1 && checkerboard[x + 1][y - 1] == temp
        && checkerboard[x - 1][y + 1] == temp1)
        sum++;
    if (sum >= 2)
        return 1;
    else {
        return 0;
    }
}

bool ifDoubleFour(int x, int y) {  //当前位置下黑棋后，是否有四四禁手的违规
    // int times = 0;
    // if (checkerboard[x+1][y+4]==0 && checkerboard[x+2][y+4]==0 && checkerboard[x+3][y+4]==0 && (checkerboard[x][y+4] == 2 || checkerboard[x+5][y+4] == 2)) times++;
    // else if (checkerboard[x+2][y+4]==0 && checkerboard[x+3][y+4]==0 && checkerboard[x+5][y+4]==0 && (checkerboard[x+1][y+4] == 2 || checkerboard[x+6][y+4] == 2)) times++;
    // else if (checkerboard[x+3][y+4]==0 && checkerboard[x+5][y+4]==0 && checkerboard[x+6][y+4]==0 && (checkerboard[x+2][y+4] == 2 || checkerboard[x+7][y+4] == 2)) times++;
    // else if (checkerboard[x+5][y+4]==0 && checkerboard[x+6][y+4]==0 && checkerboard[x+7][y+4]==0 && (checkerboard[x+3][y+4] == 2 || checkerboard[x+8][y+4] == 2)) times++;

    // if (checkerboard[x+4][y+1]==0 && checkerboard[x+4][y+2]==0 && checkerboard[x+4][y+3]==0 && (checkerboard[x+4][y] == 2 || checkerboard[x+4][y+5] == 2)) times++;
    // else if (checkerboard[x+4][y+2]==0 && checkerboard[x+4][y+3]==0 && checkerboard[x+4][y+5]==0 && (checkerboard[x+4][y+1] == 2 || checkerboard[x+4][y+6] == 2)) times++;
    // else if (checkerboard[x+4][y+3]==0 && checkerboard[x+4][y+5]==0 && checkerboard[x+4][y+6]==0 && (checkerboard[x+4][y+2] == 2 || checkerboard[x+4][y+7] == 2)) times++;
    // else if (checkerboard[x+4][y+5]==0 && checkerboard[x+4][y+6]==0 && checkerboard[x+4][y+7]==0 && (checkerboard[x+4][y+3] == 2 || checkerboard[x+4][y+8] == 2)) times++;

    // if (checkerboard[x+1][y+1]==0 && checkerboard[x+2][y+2]==0 && checkerboard[x+3][y+3]==0 && (checkerboard[x][y] == 2 || checkerboard[x+5][y+5] == 2)) times++;
    // else if (checkerboard[x+2][y+2]==0 && checkerboard[x+3][y+3]==0 && checkerboard[x+5][y+5]==0 && (checkerboard[x+1][y+1] == 2 || checkerboard[x+6][y+6] == 2)) times++;
    // else if (checkerboard[x+3][y+3]==0 && checkerboard[x+5][y+5]==0 && checkerboard[x+6][y+6]==0 && (checkerboard[x+2][y+2] == 2 || checkerboard[x+7][y+7] == 2)) times++;
    // else if (checkerboard[x+5][y+5]==0 && checkerboard[x+6][y+6]==0 && checkerboard[x+7][y+7]==0 && (checkerboard[x+3][y+3] == 2 || checkerboard[x+8][y+8] == 2)) times++;

    // if (checkerboard[x+7][y+1]==0 && checkerboard[x+6][y+2]==0 && checkerboard[x+5][y+3]==0 && (checkerboard[x+8][y] == 2 || checkerboard[x+3][y+5] == 2)) times++;
    // else if (checkerboard[x+6][y+2]==0 && checkerboard[x+5][y+3]==0 && checkerboard[x+3][y+5]==0 && (checkerboard[x+7][y+1] == 2 || checkerboard[x+2][y+6] == 2)) times++;
    // else if (checkerboard[x+5][y+3]==0 && checkerboard[x+3][y+5]==0 && checkerboard[x+2][y+6]==0 && (checkerboard[x+6][y+2] == 2 || checkerboard[x+1][y+7] == 2)) times++;
    // else if (checkerboard[x+3][y+5]==0 && checkerboard[x+2][y+6]==0 && checkerboard[x+1][y+7]==0 && (checkerboard[x+5][y+3] == 2 || checkerboard[x][y+8] == 2)) times++;

    // if (times>=2){
    //     return 1;
    // }
    // else{
    //     return 0;
    // }
    int sum = 0;
    int temp = 0;
    int temp1 = 2;
    //�����
    x += 4;
    y += 4;
    if (y >= 2 && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp && checkerboard[x][y + 3] == temp
        && checkerboard[x][y + 4] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp && checkerboard[x][y + 3] == temp1
        && checkerboard[x][y + 4] == temp && checkerboard[x][y + 5] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp1 && checkerboard[x][y + 3] == temp
        && checkerboard[x][y + 4] == temp && checkerboard[x][y + 5] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp1
        && checkerboard[x][y + 2] == temp && checkerboard[x][y + 3] == temp
        && checkerboard[x][y + 4] == temp && checkerboard[x][y + 5] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x][y - 2] == temp1 && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp && checkerboard[x][y + 2] == temp
        && checkerboard[x][y + 3] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x][y - 2] == temp1 && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp && checkerboard[x][y + 2] == temp1
        && checkerboard[x][y + 3] == temp && checkerboard[x][y + 4] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x][y - 2] == temp1 && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp1 && checkerboard[x][y + 2] == temp
        && checkerboard[x][y + 3] == temp && checkerboard[x][y + 4] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x][y - 3] == temp1 && checkerboard[x][y - 2] == temp
        && checkerboard[x][y - 1] == temp && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x][y - 3] == temp1 && checkerboard[x][y - 2] == temp
        && checkerboard[x][y - 1] == temp && checkerboard[x][y + 1] == temp1
        && checkerboard[x][y + 2] == temp && checkerboard[x][y + 3] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x][y - 3] == temp1 && checkerboard[x][y - 2] == temp
        && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp
        && checkerboard[x][y + 2] == temp && checkerboard[x][y + 3] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x][y - 4] == temp1 && checkerboard[x][y - 3] == temp
        && checkerboard[x][y - 2] == temp && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x][y - 4] == temp1 && checkerboard[x][y - 3] == temp
        && checkerboard[x][y - 2] == temp && checkerboard[x][y - 1] == temp1
        && checkerboard[x][y + 1] == temp && checkerboard[x][y + 2] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x][y - 4] == temp1 && checkerboard[x][y - 3] == temp
        && checkerboard[x][y - 2] == temp1 && checkerboard[x][y - 1] == temp
        && checkerboard[x][y + 1] == temp && checkerboard[x][y + 2] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x][y - 5] == temp1 && checkerboard[x][y - 4] == temp
        && checkerboard[x][y - 3] == temp && checkerboard[x][y - 2] == temp
        && checkerboard[x][y - 1] == temp1 && checkerboard[x][y + 1] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x][y - 5] == temp1 && checkerboard[x][y - 4] == temp
        && checkerboard[x][y - 3] == temp && checkerboard[x][y - 2] == temp1
        && checkerboard[x][y - 1] == temp && checkerboard[x][y + 1] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x][y - 5] == temp1 && checkerboard[x][y - 4] == temp
        && checkerboard[x][y - 3] == temp1 && checkerboard[x][y - 2] == temp
        && checkerboard[x][y - 1] == temp && checkerboard[x][y + 1] == temp1)
        sum++;
    //������
    if (x >= 2 && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp && checkerboard[x + 3][y] == temp
        && checkerboard[x + 4][y] == temp1)
        sum++;
    if (x >= 2 && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp && checkerboard[x + 3][y] == temp1
        && checkerboard[x + 4][y] == temp && checkerboard[x + 5][y] == temp1)
        sum++;
    if (x >= 2 && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp1 && checkerboard[x + 3][y] == temp
        && checkerboard[x + 4][y] == temp && checkerboard[x + 5][y] == temp1)
        sum++;
    if (x >= 2 && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp1
        && checkerboard[x + 2][y] == temp && checkerboard[x + 3][y] == temp
        && checkerboard[x + 4][y] == temp && checkerboard[x + 5][y] == temp1)
        sum++;
    if (x >= 3 && checkerboard[x - 2][y] == temp1 && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp && checkerboard[x + 2][y] == temp
        && checkerboard[x + 3][y] == temp1)
        sum++;
    if (x >= 3 && checkerboard[x - 2][y] == temp1 && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp && checkerboard[x + 2][y] == temp1
        && checkerboard[x + 3][y] == temp && checkerboard[x + 4][y] == temp1)
        sum++;
    if (x >= 3 && checkerboard[x - 2][y] == temp1 && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp1 && checkerboard[x + 2][y] == temp
        && checkerboard[x + 3][y] == temp && checkerboard[x + 4][y] == temp1)
        sum++;
    if (x >= 4 && checkerboard[x - 3][y] == temp1 && checkerboard[x - 2][y] == temp
        && checkerboard[x - 1][y] == temp && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp1)
        sum++;
    if (x >= 4 && checkerboard[x - 3][y] == temp1 && checkerboard[x - 2][y] == temp
        && checkerboard[x - 1][y] == temp && checkerboard[x + 1][y] == temp1
        && checkerboard[x + 2][y] == temp && checkerboard[x + 3][y] == temp1)
        sum++;
    if (x >= 4 && checkerboard[x - 3][y] == temp1 && checkerboard[x - 2][y] == temp
        && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y] == temp
        && checkerboard[x + 2][y] == temp && checkerboard[x + 3][y] == temp1)
        sum++;
    if (x >= 5 && checkerboard[x - 4][y] == temp1 && checkerboard[x - 3][y] == temp
        && checkerboard[x - 2][y] == temp && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp1)
        sum++;
    if (x >= 5 && checkerboard[x - 4][y] == temp1 && checkerboard[x - 3][y] == temp
        && checkerboard[x - 2][y] == temp && checkerboard[x - 1][y] == temp1
        && checkerboard[x + 1][y] == temp && checkerboard[x + 2][y] == temp1)
        sum++;
    if (x >= 5 && checkerboard[x - 4][y] == temp1 && checkerboard[x - 3][y] == temp
        && checkerboard[x - 2][y] == temp1 && checkerboard[x - 1][y] == temp
        && checkerboard[x + 1][y] == temp && checkerboard[x + 2][y] == temp1)
        sum++;
    if (x >= 6 && checkerboard[x - 5][y] == temp1 && checkerboard[x - 4][y] == temp
        && checkerboard[x - 3][y] == temp && checkerboard[x - 2][y] == temp
        && checkerboard[x - 1][y] == temp1 && checkerboard[x + 1][y] == temp1)
        sum++;
    if (x >= 6 && checkerboard[x - 5][y] == temp1 && checkerboard[x - 4][y] == temp
        && checkerboard[x - 3][y] == temp && checkerboard[x - 2][y] == temp1
        && checkerboard[x - 1][y] == temp && checkerboard[x + 1][y] == temp1)
        sum++;
    if (x >= 6 && checkerboard[x - 5][y] == temp1 && checkerboard[x - 4][y] == temp
        && checkerboard[x - 3][y] == temp1 && checkerboard[x - 2][y] == temp
        && checkerboard[x - 1][y] == temp && checkerboard[x + 1][y] == temp1)
        sum++;
    //���Խǻ���
    if (y >= 2 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp &&
        x >= 2 && checkerboard[x + 2][y + 2] == temp && checkerboard[x + 3][y + 3] == temp
        && checkerboard[x + 4][y + 4] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp &&
        x >= 2 && checkerboard[x + 2][y + 2] == temp && checkerboard[x + 3][y + 3] == temp1
        && checkerboard[x + 4][y + 4] == temp && checkerboard[x + 5][y + 5] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp &&
        x >= 2 && checkerboard[x + 2][y + 2] == temp1 && checkerboard[x + 3][y + 3] == temp
        && checkerboard[x + 4][y + 4] == temp && checkerboard[x + 5][y + 5] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp1 &&
        x >= 2 && checkerboard[x + 2][y + 2] == temp && checkerboard[x + 3][y + 3] == temp
        && checkerboard[x + 4][y + 4] == temp && checkerboard[x + 5][y + 5] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x - 2][y - 2] == temp1 && checkerboard[x - 1][y - 1] == temp &&
        x >= 3 && checkerboard[x + 1][y + 1] == temp && checkerboard[x + 2][y + 2] == temp
        && checkerboard[x + 3][y + 3] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x - 2][y - 2] == temp1 && checkerboard[x - 1][y - 1] == temp &&
        x >= 3 && checkerboard[x + 1][y + 1] == temp && checkerboard[x + 2][y + 2] == temp1
        && checkerboard[x + 3][y + 3] == temp && checkerboard[x + 4][y + 4] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x - 2][y - 2] == temp1 && checkerboard[x - 1][y - 1] == temp &&
        x >= 3 && checkerboard[x + 1][y + 1] == temp1 && checkerboard[x + 2][y + 2] == temp
        && checkerboard[x + 3][y + 3] == temp && checkerboard[x + 4][y + 4] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x - 3][y - 3] == temp1 && checkerboard[x - 2][y - 2] == temp &&
        x >= 4 && checkerboard[x - 1][y - 1] == temp && checkerboard[x + 1][y + 1] == temp
        && checkerboard[x + 2][y + 2] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x - 3][y - 3] == temp1 && checkerboard[x - 2][y - 2] == temp &&
        x >= 4 && checkerboard[x - 1][y - 1] == temp && checkerboard[x + 1][y + 1] == temp1
        && checkerboard[x + 2][y + 2] == temp && checkerboard[x + 3][y + 3] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x - 3][y - 3] == temp1 && checkerboard[x - 2][y - 2] == temp &&
        x >= 4 && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp
        && checkerboard[x + 2][y + 2] == temp && checkerboard[x + 3][y + 3] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x - 4][y - 4] == temp1 && checkerboard[x - 3][y - 3] == temp &&
        x >= 5 && checkerboard[x - 2][y - 2] == temp && checkerboard[x - 1][y - 1] == temp
        && checkerboard[x + 1][y + 1] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x - 4][y - 4] == temp1 && checkerboard[x - 3][y - 3] == temp &&
        x >= 5 && checkerboard[x - 2][y - 2] == temp && checkerboard[x - 1][y - 1] == temp1
        && checkerboard[x + 1][y + 1] == temp && checkerboard[x + 2][y + 2] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x - 4][y - 4] == temp1 && checkerboard[x - 3][y - 3] == temp &&
        x >= 5 && checkerboard[x - 2][y - 2] == temp1 && checkerboard[x - 1][y - 1] == temp
        && checkerboard[x + 1][y + 1] == temp && checkerboard[x + 2][y + 2] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x - 5][y - 5] == temp1 && checkerboard[x - 4][y - 4] == temp &&
        x >= 6 && checkerboard[x - 3][y - 3] == temp && checkerboard[x - 2][y - 2] == temp
        && checkerboard[x - 1][y - 1] == temp1 && checkerboard[x + 1][y + 1] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x - 5][y - 5] == temp1 && checkerboard[x - 4][y - 4] == temp &&
        x >= 6 && checkerboard[x - 3][y - 3] == temp && checkerboard[x - 2][y - 2] == temp1
        && checkerboard[x - 1][y - 1] == temp && checkerboard[x + 1][y + 1] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x - 5][y - 5] == temp1 && checkerboard[x - 4][y - 4] == temp &&
        x >= 6 && checkerboard[x - 3][y - 3] == temp1 && checkerboard[x - 2][y - 2] == temp
        && checkerboard[x - 1][y - 1] == temp && checkerboard[x + 1][y + 1] == temp1)
        sum++;
    //���Խ��߻���
    if (y >= 2 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp &&
        x >= 5 && checkerboard[x - 2][y + 2] == temp && checkerboard[x - 3][y + 3] == temp
        && checkerboard[x - 4][y + 4] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp &&
        x >= 6 && checkerboard[x - 2][y + 2] == temp && checkerboard[x - 3][y + 3] == temp1
        && checkerboard[x - 4][y + 4] == temp && checkerboard[x - 5][y + 5] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp &&
        x >= 6 && checkerboard[x - 2][y + 2] == temp1 && checkerboard[x - 3][y + 3] == temp
        && checkerboard[x - 4][y + 4] == temp && checkerboard[x - 5][y + 5] == temp1)
        sum++;
    if (y >= 2 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp1 &&
        x >= 6 && checkerboard[x - 2][y + 2] == temp && checkerboard[x - 3][y + 3] == temp
        && checkerboard[x - 4][y + 4] == temp && checkerboard[x - 5][y + 5] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x + 2][y - 2] == temp1 && checkerboard[x + 1][y - 1] == temp &&
        x >= 4 && checkerboard[x - 1][y + 1] == temp && checkerboard[x - 2][y + 2] == temp
        && checkerboard[x - 3][y + 3] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x + 2][y - 2] == temp1 && checkerboard[x - +1][y - 1] == temp &&
        x >= 5 && checkerboard[x - 1][y + 1] == temp && checkerboard[x - 2][y + 2] == temp1
        && checkerboard[x - 3][y + 3] == temp && checkerboard[x - 4][y + 4] == temp1)
        sum++;
    if (y >= 3 && checkerboard[x + 2][y - 2] == temp1 && checkerboard[x + 1][y - 1] == temp &&
        x >= 5 && checkerboard[x - 1][y + 1] == temp1 && checkerboard[x - 2][y + 2] == temp
        && checkerboard[x - 3][y + 3] == temp && checkerboard[x - 4][y + 4] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x + 3][y - 3] == temp1 && checkerboard[x + 2][y - 2] == temp &&
        x >= 3 && checkerboard[x + 1][y - 1] == temp && checkerboard[x - 1][y + 1] == temp
        && checkerboard[x - 2][y + 2] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x + 3][y - 3] == temp1 && checkerboard[x + 2][y - 2] == temp &&
        x >= 4 && checkerboard[x + 1][y - 1] == temp && checkerboard[x - 1][y + 1] == temp1
        && checkerboard[x - 2][y + 2] == temp && checkerboard[x - 3][y + 3] == temp1)
        sum++;
    if (y >= 4 && checkerboard[x + 3][y - 3] == temp1 && checkerboard[x + 2][y - 2] == temp &&
        x >= 4 && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp
        && checkerboard[x - 2][y + 2] == temp && checkerboard[x - 3][y + 3] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x + 4][y - 4] == temp1 && checkerboard[x + 3][y - 3] == temp &&
        x >= 2 && checkerboard[x + 2][y - 2] == temp && checkerboard[x + 1][y - 1] == temp
        && checkerboard[x - 1][y + 1] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x + 4][y - 4] == temp1 && checkerboard[x + 3][y - 3] == temp &&
        x >= 3 && checkerboard[x + 2][y - 2] == temp && checkerboard[x + 1][y - 1] == temp1
        && checkerboard[x - 1][y + 1] == temp && checkerboard[x - 2][y + 2] == temp1)
        sum++;
    if (y >= 5 && checkerboard[x + 4][y - 4] == temp1 && checkerboard[x + 3][y - 3] == temp &&
        x >= 3 && checkerboard[x + 2][y - 2] == temp1 && checkerboard[x + 1][y - 1] == temp
        && checkerboard[x - 1][y + 1] == temp && checkerboard[x - 2][y + 2] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x + 5][y - 5] == temp1 && checkerboard[x + 4][y - 4] == temp &&
        x >= 2 && checkerboard[x + 3][y - 3] == temp && checkerboard[x + 2][y - 2] == temp
        && checkerboard[x + 1][y - 1] == temp1 && checkerboard[x - 1][y + 1] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x + 5][y - 5] == temp1 && checkerboard[x + 4][y - 4] == temp &&
        x >= 2 && checkerboard[x + 3][y - 3] == temp && checkerboard[x + 2][y - 2] == temp1
        && checkerboard[x + 1][y - 1] == temp && checkerboard[x - 1][y + 1] == temp1)
        sum++;
    if (y >= 6 && checkerboard[x + 5][y - 5] == temp1 && checkerboard[x + 4][y - 4] == temp &&
        x >= 2 && checkerboard[x + 3][y - 3] == temp1 && checkerboard[x + 2][y - 2] == temp
        && checkerboard[x + 1][y - 1] == temp && checkerboard[x - 1][y + 1] == temp1)
        sum++;
    if (sum >= 2) {
        return 1;
    }
    else {
        return 0;
    }
}

bool ifLongLine(int x, int y) {  //当前位置下黑棋后，是否有长连禁手的违规
    int Flag = 0;
    for (int i = -5; i <= 0; i++) {
        int flag1 = 1;
        for (int j = 0; j <= 5; j++) {
            if (checkerboard[x + 4 + i + j][y + 4] != 0) {
                flag1 = 0;
                break;
            }
        }
        if (flag1) {
            Flag = 1;
            return 1;
        }
    }
    for (int i = -5; i <= 0; i++) {
        int flag2 = 1;
        for (int j = 0; j <= 5; j++) {
            if (checkerboard[x + 4][y + 4 + i + j] != 0) {
                flag2 = 0;
                break;
            }
        }
        if (flag2) {
            Flag = 1;
            return 1;
        }
    }
    for (int i = -5; i <= 0; i++) {
        int flag3 = 1;
        for (int j = 0; j <= 5; j++) {
            if (checkerboard[x + 4 + i + j][y + 4 + i + j] != 0) {
                flag3 = 0;
                break;
            }
        }
        if (flag3) {
            Flag = 1;
            return 1;
        }
    }
    for (int i = -5; i <= 0; i++) {
        int flag4 = 1;
        for (int j = 0; j <= 5; j++) {
            if (checkerboard[x + 4 - i - j][y + 4 + i + j] != 0) {
                flag4 = 0;
                break;
            }
        }
        if (flag4) {
            Flag = 1;
            return 1;
        }
    }
    if (Flag == 0) {
        return 0;
    }
    return 0;
}
