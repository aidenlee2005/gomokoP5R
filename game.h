#include<iostream>
#include<easyx.h>
#include<stdio.h>
#include<ctime>
#include<random>

using namespace std;

extern ExMessage msg;
extern char username[15];

IMAGE backgroundGame;
IMAGE backHomeBox;
IMAGE chessPiece[4];

int checkerboard[24][24] = {}; // 2:可以落子；3:棋盘边缘；1:白子；0:黑子。为使棋盘边缘的规则判断处理更为便捷, 防止数组越界, 将数组大小建立为24*24
int score[24][24] = {};
int reconsider_member[24][24];
int reconsider_score[24][24];
int history[230][2] = {}; //history[i]表示循环变量为i时, 下棋的位置
int x_best;
int y_best;
int x_place;
int y_place;
int step;  //记录步骤数

int ifSet = 1;
int ifLeave = 1;

void place(int x, int y, int color) {  //在棋盘位置为x,y的位置放下子
    setlinecolor(BLACK);
    drawAlpha(&chessPiece[color], 83 + 34.45 * (y - 1), 140 + 34.5 * (x - 1));
}

void switchSceneAtGame(ExMessage* msg) {
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInrec(msg, 80, 140, 595, 651)) {
            x_place = (msg->y - 135.75) / 34.5 + 1;
            y_place = (msg->x - 79.75) / 34.5 + 1;
            if (checkerboard[x_place + 4][y_place + 4] != 2) {
                return;
            }
            placeOn();
            Sleep(100);
            place(x_place, y_place, playerSide);
            ifSet = 1;  //下棋
        }
        else if (isInrec(msg, 732, 302, 891, 350)) {
            ifSet = 2;  //hint
        }
        else if (isInrec(msg, 703, 393, 866, 440)) {
            ifSet = 3;  //undo
        }
        else if (isInrec(msg, 684, 472, 831, 519)) {
            ifSet = 4;  //save
        }
        else if (isInrec(msg, 640, 564, 803, 613)) {
            ifSet = 5;  //menu
        }
    }
}

void init_board() {
    for (int i = 0; i < 25; i++) { //棋盘初始化
        for (int j = 0; j < 25; j++) {
            if (i >= 5 && i <= 19 && j >= 5 && j <= 19) {
                checkerboard[i][j] = 2;
            }
            else {
                checkerboard[i][j] = 3;
            }
        }
    }
    for (int i = 0; i < 230; i++) {   //历史记录初始化
        for (int j = 0; j < 2; j++) {
            history[i][j] = 0;
        }
    }

}

void printBoard() {
    putimage(0, 0, &backgroundGame);
    for (int i = 1; i <= 15; i++) {
        for (int j = 1; j <= 15; j++) {
            if (checkerboard[i+4][j+4] == 1) {
                place(i, j, 1);
            }
            if (checkerboard[i + 4][j + 4] == 0) {
                place(i, j, 0);
            }
        }
    }
}

void backHome(ExMessage* msg) {
    putimage(0, 0, &backHomeBox);
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInrec(msg, 642, 373, 775, 434)) {
            ifLeave = 2;
        }
        else if (isInrec(msg, 800, 378, 904, 437)) {
            ifLeave = 0;
        }
    }
}

int ifSaveContinue = 0;

void game(int playerSide) {
    mainMenuOff();
    gameOn();
    srand(time(0));
    loadimage(&backgroundGame, "./picture/game.jpg", getwidth(), getheight());
    loadimage(&backHomeBox, "./picture/backHome.jpg",getwidth(), getheight());
    loadimage(&chessPiece[0], "./picture/Black.png", 24, 24);
    loadimage(&chessPiece[1], "./picture/White.png", 24, 24);
    loadimage(&chessPiece[2], "./picture/Grey1.png", 24, 24);
    loadimage(&chessPiece[3], "./picture/Grey2.png", 24, 24);
    printBoard();
    Sleep(500);
    int ifGreet = 0;
    int encourage[200] = { 0 };
    for (int i = step;; i++) {
        if (i >= 226) {
            gameOff();
            drawOn();
            printBoard();
            settextcolor(WHITE);
            settextstyle(27, 0, "字魂方方先锋体");
            outtextxy(704, 152, "看来咱们势均力敌，下次再战！");
            Sleep(1000);
            MessageBox(NULL, "和棋", "游戏结束", MB_SYSTEMMODAL);
            drawOff();
            mainMenuOn();
            return;
        }
        if (i % 2 == playerSide) { //人机：玩家黑方时，i为偶数行，玩家白方时，i为奇数行
            printBoard();
            if (step == 1 && i == step && ifGreet == 0) {
                ifGreet = 1;
                settextcolor(WHITE);
                settextstyle(27, 0, "字魂方方先锋体");
                outtextxy(704, 156, "期待与你的对决,");
                outtextxy(880, 156, username);
                Sleep(1000);
                outtextxy(704, 156, "这一盘你白子后手，我先来下。");
            }
            Sleep(900);
            placeOn();
            Sleep(100);
            if (i != 1) {
                AI_operation(playerSide);
            }
            else {
                x_best = 8;
                y_best = 8;
            }
            history[i][0] = x_best;
            history[i][1] = y_best;
            checkerboard[x_best + 4][y_best + 4] = 1-playerSide;
            place(x_best, y_best,1-playerSide);
            if (ifWin(x_best, y_best)) {
                gameOff();
                loseOn();
                settextcolor(WHITE);
                settextstyle(27, 0, "字魂方方先锋体");
                outtextxy(704, 156, "你输了，      ");
                outtextxy(800, 157, username);
                Sleep(1000);
                if (MessageBox(NULL, "电脑获胜。是否回到上一步重来", "游戏结束", MB_YESNO | MB_SYSTEMMODAL)==IDYES) {
                    gameOn();
                    loseOff();
                    checkerboard[history[i][0] + 4][history[i][1] + 4] = 2;
                    checkerboard[history[i - 1][0] + 4][history[i - 1][1] + 4] = 2;
                    history[i - 1][0] = 0;
                    history[i][0] = 0;
                    history[i - 1][1] = 0;
                    history[i][1] = 0;
                    i -= 2;
                    printBoard();
                    Sleep(500);
                    continue;
                }
                else {
                    mainMenuOn();
                    loseOff();
                    return;
                }
            }
        }
        else {
            ifSet = 0;
            printBoard();
            if (step != 1 && i == step && ifGreet == 0) {
                ifGreet = 1;
                settextcolor(WHITE);
                settextstyle(27, 0, "字魂方方先锋体");
                if (playerSide == 0) {
                    outtextxy(704, 156, "让我们继续游戏吧！");
                    outtextxy(907, 156, username);
                    Sleep(1000);
                    outtextxy(704, 156, "这一盘你黑子先手，轮到你了。");
                }
                else {
                    outtextxy(704, 156, "让我们继续游戏吧！");
                    outtextxy(907, 156, username);
                    Sleep(1000);
                    outtextxy(704, 156, "这一盘你白子后手，轮到你了。");
                }
            }
            if (step == 1 && i == step && ifGreet == 0) {
                ifGreet = 1;
                settextcolor(WHITE);
                settextstyle(27, 0, "字魂方方先锋体");
                if (playerSide == 0) {
                    outtextxy(704, 156, "期待与你的对决！");
                    outtextxy(880, 156, username);
                    Sleep(1000);
                    outtextxy(704, 156, "这一盘你黑子先手，轮到你了。");
                }
                else {
                    outtextxy(704, 156, "期待与你的对决！");
                    outtextxy(880, 156, username);
                    Sleep(1000);
                    outtextxy(704, 156, "这一盘你白子后手，轮到你了。");
                }
            }
            Sleep(200);
            while (1) {
                int hintx;
                int hinty;
                if (i != 1) {
                    hintx = hintX();
                    hinty = hintY();
                }
                else {
                    hintx = 8;
                    hinty = 8;
                }
                peekmessage(&msg);
                switchSceneAtGame(&msg);
                if (ifSet == 1) { //下棋
                    if (encourage[i]==0 && x_place == hintx && y_place == hinty && !ifWin(x_place,y_place)) {
                        int Random = rand() % 11;
                        if (i >= 5 && Random <= 4) {
                            settextcolor(WHITE);
                            settextstyle(27, 0, "字魂方方先锋体");
                            if (Random <= 2) {
                                outtextxy(720, 152, "下的不错嘛");
                            }
                            else {
                                outtextxy(720, 152, "真是一步好棋");
                            }
                            Sleep(1000);
                        }
                    }
                    history[i][0] = x_place;
                    history[i][1] = y_place;
                    checkerboard[x_place + 4][y_place + 4] = playerSide;
                    if (playerSide == 0 && ifLongLine(x_place, y_place)) {
                        gameOff();
                        loseOn();
                        settextcolor(WHITE);
                        settextstyle(27, 0, "字魂方方先锋体");
                        outtextxy(704, 156, "下的不错，可惜是个禁手呢~");
                        Sleep(1000);
                        if (MessageBox(NULL, "长连禁手，电脑获胜。是否回到上一步重来", "游戏结束", MB_YESNO | MB_SYSTEMMODAL) == IDYES) {
                            gameOn();
                            loseOff();
                            checkerboard[history[i][0] + 4][history[i][1] + 4] = 2;
                            history[i][0] = 0;
                            history[i][1] = 0;
                            i -- ;
                            printBoard();
                            Sleep(500);
                            continue;
                        }
                        else {
                            mainMenuOn();
                            loseOff();
                            return;
                        }
                    }
                    if (ifWin(x_place, y_place)) {
                        gameOff();
                        winOn();
                        settextcolor(WHITE);
                        settextstyle(27, 0, "字魂方方先锋体");
                        outtextxy(704, 156, "不错嘛，      ");
                        outtextxy(800, 157, username);
                        Sleep(1000);
                        MessageBox(NULL, "玩家获胜", "游戏结束", MB_SYSTEMMODAL);
                        winOff();
                        mainMenuOn();
                        return;
                    }
                    if (playerSide == 0 && ifDoubleThree(x_place, y_place)) {
                        gameOff();
                        loseOn();
                        settextcolor(WHITE);
                        settextstyle(27, 0, "字魂方方先锋体");
                        outtextxy(704, 156, "下的不错，可惜是个禁手呢~");
                        Sleep(1000);
                        if (MessageBox(NULL, "三三禁手，电脑获胜。是否回到上一步重来", "游戏结束", MB_YESNO | MB_SYSTEMMODAL) == IDYES) {
                            gameOn();
                            loseOff();
                            checkerboard[history[i][0] + 4][history[i][1] + 4] = 2;
                            history[i][0] = 0;
                            history[i][1] = 0;
                            i -- ;
                            printBoard();
                            Sleep(500);
                            continue;
                        }
                        else {
                            mainMenuOn();
                            loseOff();
                            return;
                        }
                        return;
                    }
                    if (playerSide == 0 && ifDoubleFour(x_place, y_place)) {
                        gameOff();
                        loseOn();
                        settextcolor(WHITE);
                        settextstyle(27, 0, "字魂方方先锋体");
                        outtextxy(704, 156, "下的不错，可惜是个禁手呢~");
                        Sleep(1000);
                        if (MessageBox(NULL, "四四禁手，电脑获胜。是否回到上一步重来", "游戏结束", MB_YESNO | MB_SYSTEMMODAL) == IDYES) {
                            gameOn();
                            loseOff();
                            checkerboard[history[i][0] + 4][history[i][1] + 4] = 2;
                            history[i][0] = 0;
                            history[i][1] = 0;
                            i --;
                            printBoard();
                            Sleep(500);
                            continue;
                        }
                        else {
                            loseOff();
                            return;
                        }
                        return;
                    }
                    break;
                }
                if (ifSet == 2) {  //提示
                    encourage[i] = 1;
                    settextcolor(WHITE);
                    settextstyle(27, 0, "字魂方方先锋体");
                    outtextxy(705, 156, "好心提醒你，试试这里？           ");
                    for (int times = 0; times < 3; times++) {
                        place(hintx, hinty, 2);
                        Sleep(500);
                        place(hintx, hinty, 3);
                        Sleep(500);
                    }
                    i--;
                    break;
                }
                if (ifSet == 3) {  //悔棋 
                    if (i != 1) {
                        checkerboard[history[i - 2][0] + 4][history[i - 2][1] + 4] = 2;
                        checkerboard[history[i - 1][0] + 4][history[i - 1][1] + 4] = 2;
                        history[i - 1][0] = 0;
                        history[i - 2][0] = 0;
                        history[i - 1][1] = 0;
                        history[i - 2][1] = 0;
                        i -= 3;
                        printBoard();
                        Sleep(500);
                        break;
                    }
                    else {
                        settextcolor(WHITE);
                        settextstyle(27, 0, "字魂方方先锋体");
                        outtextxy(720, 156, "对局尚未开始，何来悔棋？");
                        Sleep(1500);
                        i--;
                        break;
                    }
                }
                if (ifSet == 4) {  //保存
                    gameOff();
                    mainMenuOn();
                    step = i;
                    Save();
                    if (ifSaveContinue) {
                        mainMenuOff();
                        gameOn();
                        i--;
                        break;
                    }
                    else {
                        return;
                    }
                }
                if (ifSet == 5) {  //回到主界面
                    gameOff();
                    ifLeave = 1;
                    putimage(0, 0, &backHomeBox);
                    while (1) {
                        peekmessage(&msg);
                        backHome(&msg);
                        if (ifLeave == 2) {
                            mainMenuOn();
                            return;
                        }
                        else if(ifLeave == 0) {
                            i--;
                            gameOn();
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
}

