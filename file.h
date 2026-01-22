#pragma warning(disable:4996)
#pragma warning(disable:6031)
#include<iostream>
#include<fstream>
#include<stdio.h>
#include<stdlib.h>
#include<iomanip>
#include<easyx.h>
using namespace std;
extern int checkerboard[24][24];
extern int score[24][24];
extern int reconsider_member[24][24];
extern int reconsider_score[24][24];
extern int history[230][2];
extern int step;
extern char file1name[11];
extern char file2name[11];
extern char file3name[11];

extern int playerSide;

void readFileName(int recordNumber) {  //读取该存档的名字，并打印
    FILE* fp;
    switch (recordNumber)
    {
    case 1: {
        fp = fopen("./data1.txt", "r");
        fscanf(fp, "%s", file1name);
        break;
    }
    case 2: {
        fp = fopen("./data2.txt", "r");
        fscanf(fp, "%s", file2name);
        break;
    }
    default:
    case 3: {
        fp = fopen("./data3.txt", "r");
        fscanf(fp, "%s", file3name);
        break;
    }
    }
    if (fp == NULL) {  //如果读取不了，则发出提示
        printf("\033[1m  存档%d:\033[0m 未命名新存档\n", recordNumber);
        return;
    }
    fclose(fp);
}

int readFileType(int recordNumber) {  //读取该存档的先后手
    FILE* fp;
    char s[12];
    switch (recordNumber)
    {
    case 1: {
        fp = fopen("./data1.txt", "r");
        break;
    }
    case 2: {
        fp = fopen("./data2.txt", "r");
        break;
    }
    default:
    case 3: {
        fp = fopen("./data3.txt", "r");
        break;
    }
    }
    if (fp == NULL) {  //如果读取不了，则发出提示
        printf("\033[1m  存档%d:\033[0m 未命名新存档\n", recordNumber);
        return 0;
    }
    fscanf(fp, "%s", s);
    int x = 0;
    fscanf(fp, "%d", &x);
    fclose(fp);
    return x;
}

void writeRecordFile(int recordNumber, char s[]) {  //把数据记录成存档
    FILE* fp;
    switch (recordNumber)
    {
    case 1: {
        fp = fopen("./data1.txt", "w");
        break;
    }
    case 2: {
        fp = fopen("./data2.txt", "w");
        break;
    }
    default:
    case 3: {
        fp = fopen("./data3.txt", "w");
        break;
    }
    }
    if (fp == NULL) {
        return;
    }
    fprintf(fp, "%s\n", s);
    fprintf(fp, "%d\n", playerSide);
    fprintf(fp, "%d\n", step);  //把当前步数的数据打印到文件里
    for (int i = 0; i < 24; i++) {  //把棋盘的数据打印到文件里
        for (int j = 0; j < 24; j++) {
            fprintf(fp, "%d ", checkerboard[i][j]);
        }
    }
    for (int i = 0; i < 150; i++) {   //把本局历史下棋记录打印到文件里
        for (int j = 0; j < 2; j++) {
            fprintf(fp, "%d ", history[i][j]);
        }
    }
    fclose(fp);
}

void readRecordFile(int recordNumber) {  //读档
    FILE* fp;
    switch (recordNumber)
    {
    case 1: {
        fp = fopen("./data1.txt", "r");
        break;
    }
    case 2: {
        fp = fopen("./data2.txt", "r");
        break;
    }
    default:
    case 3: {
        fp = fopen("./data3.txt", "r");
        break;
    }
    }
    if (fp == NULL) {  //如果读取不了，则发出提示
        printf("[系统]Error Occurred.\n");
        step = -1;
        return;
    }
    char s[11];
    fscanf(fp, "%s", s);
    fscanf(fp, "%d", &playerSide);
    fscanf(fp, "%d\n", &step);  //读取当前步数
    for (int i = 0; i < 24; i++) {  //读取棋盘数据
        for (int j = 0; j < 24; j++) {
            fscanf(fp, "%d ", &checkerboard[i][j]);
        }
    }
    for (int i = 0; i < 150; i++) {   //读取本局下棋历史记录
        for (int j = 0; j < 2; j++) {
            fscanf(fp, "%d ", &history[i][j]);
        }
    }
    fclose(fp);
}

void deleteFile(int chosenFile) {  //清空存档
    FILE* fp;
    switch (chosenFile)
    {
    case 1: {
        fp = fopen("./data1.txt", "w");
        break;
    }
    case 2: {
        fp = fopen("./data2.txt", "w");
        break;
    }
    default:
    case 3: {
        fp = fopen("./data3.txt", "w");
        break;
    }
    }
    if (fp == NULL) {
        return;
    }
    char s[11] = "$nodata";
    fprintf(fp, "%s\n", s);
    fprintf(fp, "%d\n", 0);
    fprintf(fp, "%d\n", 1);  //把当前步数的数据打印到文件里

    char data[10000] = "3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 ";
    fprintf(fp, "%s\n", data);
    fclose(fp);
}