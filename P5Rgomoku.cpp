/*
    大一计概大作业：P5RGomoku
    作者：李首赫（PKU）2400017780 

    更新日志：
    2024.11.23  gomoku1.0 完成规则判断、人人对战程序编写
    2024.11.26  gomoku2.0 完成人机逻辑初步
                gomoku2.1 完成人机逻辑进阶 
    2024.11.27  gomoku3.0 完成读盘、存盘基本功能
    2024.11.29  gomoku3.1 单存档升级为多存档管理
    2024.12.01  gomoku3.2 增添“提示”“认输”等零碎功能
    2024.12.04  gomoku3.3 改变输出字体的颜色和样式，增添美观性
    2024.12.09  gomoku4.0 完成图形化界面初步设计（主界面+游戏界面）
    2024.12.11  gomoku4.1 完善图形化界面（读盘存盘+设置界面）
    2024.12.12  gomoku4.2 改善人性化设计（音乐、音效、用户名）
*/


#include<iostream>
#include<easyx.h>
#include<stdio.h>
#include<stdlib.h>
#include<fstream>
#include<Windows.h>
#include "musicAndEffect.h"
#include "UIfunction.h"
#include "rule.h"
#include "AI.h"
#include "file.h"
#include "game-save.h"
#include "game.h"
#include "archive_manage.h"
#include "setting.h"

using namespace std;

char username[15] = {};
int music = 1;
int soundEffect = 1;
int playerSide = 0; //0表示黑方，1表示白方
int tempplayerSide = playerSide;

ExMessage msg;

enum menuOp {
    Home,
    Game,
    Archive,
    Settings
};

menuOp menuState = Home;

struct Resource {
    IMAGE bgimg[5];
}res,alphares;

void res_init(struct Resource* res) {
    loadimage(res->bgimg + 0, "./picture/home.jpg", getwidth(), getheight());
    loadimage(res->bgimg + 1, "./picture/game.jpg", getwidth(), getheight());
    loadimage(res->bgimg + 2, "./picture/file.jpg", getwidth(), getheight());
    loadimage(res->bgimg + 3, "./picture/settings.jpg", getwidth(), getheight());
}

void readUsername() {
    FILE* fp;
    fp = fopen("./name.txt", "r");
    fscanf(fp, "%s", username);
    fscanf(fp, "%d",&music);
    fscanf(fp, "%d", &soundEffect);
    fscanf(fp, "%d",&playerSide);
    tempplayerSide = playerSide;
    if (fp == NULL) {
        printf("error occures");
        return;
    }
    fclose(fp);
}

int archiveBack = 0;

void switchSceneAtHome(ExMessage* msg) {
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInQua(msg, 148, 442, 483, 415, 492, 525, 132, 518)){
            step = 1;
            init_board();
            menuState = Game;
        }
        else if (isInQua(msg, 142, 352, 416, 280, 449, 377, 141, 414)) {
            archiveBack = 0;
            menuState = Archive;
        }
        else if (isInQua(msg, 135, 537, 462, 567, 451, 681, 103, 611)) {
            menuState = Settings;
        }
    }
    putimage(0, 0, res.bgimg + menuState);
}


int main()
{
    readUsername();
    mainMenuOn();
    initgraph(1200, 700);
    HWND hnd = GetHWnd();
    SetWindowText(hnd, "GomokuGame(P5Rstyle)");
    res_init(&res);
    putimage(0, 0, res.bgimg + 0);
    while (1) {
        switch(menuState){
        case Home:
            peekmessage(&msg);
            switchSceneAtHome(&msg);
            break;
        case Game:
            game(playerSide);
            playerSide = tempplayerSide;
            tempplayerSide = playerSide;
            menuState = Home;
            break;
        case Archive:
            archiveManage();
            if (archiveBack == 1) {
                menuState = Game;
            }
            else {
                menuState = Home;
                putimage(0, 0, res.bgimg + 0);
                Sleep(50);
            }
            break;
        case Settings:
            setting();
            menuState = Home;
            break;
        }
    }
}

