#include<iostream>
#include<stdlib.h>
#include<iomanip>

using namespace std;
extern int checkerboard[24][24];
extern int score[24][24];
extern int reconsider_member[24][24];
extern int reconsider_score[24][24];
extern int x_best;
extern int y_best;

extern int playerSide;

void clearArray() {  //清空得分数组
    for (int i = 0; i < 24; i++) {
        for (int j = 0; j < 24; j++) {
            score[i][j] = 0;
            reconsider_score[i][j] = 0;
        }
    }
}

void clearReconsiderMember() {   //清空“重新考虑”数组
    for (int i = 0; i < 24; i++) {
        for (int j = 0; j < 24; j++) {
            reconsider_member[i][j] = 0;
        }
    }
}

int weight(int conti, int end_blank) {  //计算落子后每一个方向的得分：conti连子数、end_blank两端未被堵的个数
    if (conti == 6 && playerSide == 0) {
        return 100000;
    }
    if (conti == 5) {
        return 100000;    //如果能形成五连子
    }
    else if (conti == 4) {   //如果能形成四连
        switch (end_blank) {
        case 0:return 1000;   //活四
        case 1:return 3000;   //两端堵一个
        case 2:return 50000;  //两端堵两个
        default:return 0;
        }
    }
    else if (conti == 3) {
        switch (end_blank) {
        case 0:return 500;
        case 1:return 1000;
        case 2:return 3000;
        default:return 0;
        }
    }
    else if (conti == 2) {
        switch (end_blank) {
        case 0:return 100;
        case 1:return 200;
        case 2:return 500;
        default:return 0;
        }
    }
    else {
        switch (end_blank) {
        case 0:return 30;
        case 1:return 50;
        case 2:return 100;
        default:return 0;
        }
    }
}

int countScore(int x, int y, int type) {  //type=1 白子 AI的分数，type = 0 黑子 玩家的分数
    int sum = 0;
    //竖直方向
    int conti_1 = 1;   //连子数
    int end_point_blank_1 = 0;   //两端未被堵的个数
    int count_1 = 0;  //循环时计数的变量
    while (true) {
        count_1++;
        if (checkerboard[x + 4 + count_1][y + 4] != type) {
            if (checkerboard[x + 4 + count_1][y + 4] == 2) {
                end_point_blank_1++;
            }
            conti_1 += count_1 - 1;
            break;
        }
    }
    count_1 = 0;
    while (true) {
        count_1++;
        if (checkerboard[x + 4 - count_1][y + 4] != type) {
            if (checkerboard[x + 4 - count_1][y + 4] == 2) {
                end_point_blank_1++;
            }
            conti_1 += count_1 - 1;
            break;
        }
    }
    sum += weight(conti_1, end_point_blank_1);  //总得分加上这个方向的得分

    //水平方向
    int conti_2 = 1;
    int end_point_blank_2 = 0;
    int count_2 = 0;
    while (true) {
        count_2++;
        if (checkerboard[x + 4][y + 4 + count_2] != type) {
            if (checkerboard[x + 4][y + 4 + count_2] == 2) {
                end_point_blank_2++;
            }
            conti_2 += count_2 - 1;
            break;
        }
    }
    count_2 = 0;
    while (true) {
        count_2++;
        if (checkerboard[x + 4][y + 4 - count_2] != type) {
            if (checkerboard[x + 4][y + 4 - count_2] == 2) {
                end_point_blank_2++;
            }
            conti_2 += count_2 - 1;
            break;
        }
    }
    sum += weight(conti_2, end_point_blank_2);

    //左斜方向
    int conti_3 = 1;
    int end_point_blank_3 = 0;
    int count_3 = 0;
    while (true) {
        count_3++;
        if (checkerboard[x + 4 + count_3][y + 4 + count_3] != type) {
            if (checkerboard[x + 4 + count_3][y + 4 + count_3] == 2) {
                end_point_blank_3++;
            }
            conti_3 += count_3 - 1;
            break;
        }
    }
    count_3 = 0;
    while (true) {
        count_3++;
        if (checkerboard[x + 4 - count_3][y + 4 - count_3] != type) {
            if (checkerboard[x + 4 - count_3][y + 4 - count_3] == 2) {
                end_point_blank_3++;
            }
            conti_3 += count_3 - 1;
            break;
        }
    }
    sum += weight(conti_3, end_point_blank_3);

    //右斜方向
    int conti_4 = 1;
    int end_point_blank_4 = 0;
    int count_4 = 0;
    while (true) {
        count_4++;
        if (checkerboard[x + 4 + count_4][y + 4 - count_4] != type) {
            if (checkerboard[x + 4 + count_4][y + 4 - count_4] == 2) {
                end_point_blank_4++;
            }
            conti_4 += count_4 - 1;
            break;
        }
    }
    count_4 = 0;
    while (true) {
        count_4++;
        if (checkerboard[x + 4 - count_4][y + 4 + count_4] != type) {
            if (checkerboard[x + 4 - count_4][y + 4 + count_4] == 2) {
                end_point_blank_4++;
            }
            conti_4 += count_4 - 1;
            break;
        }
    }
    sum += weight(conti_4, end_point_blank_4);

    return sum;
}

int AI_reconsider_score() {  //假设AI是黑棋，计算当前状况下的最优得分
    int Max = 0;
    for (int i = 1; i <= 15; i++) {
        for (int j = 1; j <= 15; j++) {
            if (checkerboard[i + 4][j + 4] == 2) {
                score[i + 4][j + 4] = countScore(i, j, 1) + countScore(i, j, 0);  //黑子得分（进攻得分）+白子得分（防守得分）
                if (score[i + 4][j + 4] > Max) {
                    Max = score[i + 4][j + 4];
                }
            }
        }
    }
    return Max;
}

void AI_reconsider() {  //当第一层思考有多个最大得分点，则重新考虑，找出使黑棋下一步的最优得分最小的位点
    int Min = INT32_MAX;
    for (int i = 1; i <= 15; i++) {
        for (int j = 1; j <= 15; j++) {
            if (reconsider_member[i + 4][j + 4] == 1) {
                checkerboard[i + 4][j + 4] = 1;  //模拟在此处下白棋
                if (AI_reconsider_score() < Min) {
                    Min = AI_reconsider_score();
                    x_best = i;
                    y_best = j;
                }
                checkerboard[i + 4][j + 4] = 2;  //结束模拟（回溯）
            }
        }
    }
}

void AI_operation(int playerSide) {
    if (playerSide == 0) {
        clearArray();
        x_best = 0;
        y_best = 0;
        int Max = 0;
        int replicate = 0;  //最大得分点的重复次数
        for (int i = 1; i <= 15; i++) {
            for (int j = 1; j <= 15; j++) {
                if (checkerboard[i + 4][j + 4] == 2) {
                    score[i + 4][j + 4] = countScore(i, j, 1) + countScore(i, j, 0);  //白子得分（进攻得分）+黑子得分（防守得分）
                    if (score[i + 4][j + 4] >= Max) {
                        if (score[i + 4][j + 4] > Max) {
                            replicate = 0;
                            clearReconsiderMember();
                        }
                        if (score[i + 4][j + 4] == Max) {
                            replicate++;
                        }
                        Max = score[i + 4][j + 4];
                        reconsider_member[i + 4][j + 4] = 1;
                        x_best = i;
                        y_best = j;
                        if (replicate != 0) {   //如果同时有多个最大得分点
                            AI_reconsider();
                        }
                    }
                }
            }
        }
    }
    else {
        clearArray();
        x_best = 0;
        y_best = 0;
        int Max = 0;
        int replicate = 0;  //最大得分点的重复次数
        for (int i = 1; i <= 15; i++) {
            for (int j = 1; j <= 15; j++) {
                if (checkerboard[i + 4][j + 4] == 2 &&  ifDoubleFour(i, j) == 0 && ifDoubleThree(i, j) == 0) {
                    score[i + 4][j + 4] = countScore(i, j, 1) + countScore(i, j, 0);  //白子得分（进攻得分）+黑子得分（防守得分）
                    if (score[i + 4][j + 4] >= Max) {
                        if (score[i + 4][j + 4] > Max) {
                            replicate = 0;
                            clearReconsiderMember();
                        }
                        if (score[i + 4][j + 4] == Max) {
                            replicate++;
                        }
                        Max = score[i + 4][j + 4];
                        reconsider_member[i + 4][j + 4] = 1;
                        x_best = i;
                        y_best = j;
                        if (replicate != 0) {   //如果同时有多个最大得分点
                            AI_reconsider();
                        }
                    }
                }
            }
        }
    }
}

int hintX() {  //AI从黑棋角度出发，计算当前状况下最优落子纵坐标
    int Max = 0;
    int bestX = 0;
    for (int i = 1; i <= 15; i++) {
        for (int j = 1; j <= 15; j++) {
            if (checkerboard[i + 4][j + 4] == 2) {  //能落子的位置
                score[i + 4][j + 4] = countScore(i, j, 1) + countScore(i, j, 0);  //黑子得分（进攻得分）+白子得分（防守得分）
                if (score[i + 4][j + 4] > Max) {
                    Max = score[i + 4][j + 4];
                    bestX = i;
                }
            }
        }
    }
    return bestX;
}

int hintY() {  //AI从黑棋角度出发，计算当前状况下最优落子横坐标
    int Max = 0;
    int bestY = 0;
    for (int i = 1; i <= 15; i++) {
        for (int j = 1; j <= 15; j++) {
            if (checkerboard[i + 4][j + 4] == 2) {
                score[i + 4][j + 4] = countScore(i, j, 1) + countScore(i, j, 0);  //黑子得分（进攻得分）+白子得分（防守得分）
                if (score[i + 4][j + 4] > Max) {
                    Max = score[i + 4][j + 4];
                    bestY = j;
                }
            }
        }
    }
    return bestY;
}
