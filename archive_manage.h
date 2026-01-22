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

int currentChoose = 0;

extern ExMessage msg;

extern int tempplayerSide;

IMAGE archiveBackground[5];
IMAGE backHomeBoxArchive;
IMAGE clearBox;
extern IMAGE senteorgote[2];
IMAGE homepage;

int archiveChoice = 0;

void showfilenameArchive(int choice) {
    putimage(0, 0, &archiveBackground[choice]);
    readFileName(1);
    readFileName(2);
    readFileName(3);
    int x1 = readFileType(1);
    int x2 = readFileType(2);
    int x3 = readFileType(3);
    drawAlpha(&senteorgote[x1], 58, 121);
    drawAlpha(&senteorgote[x2], 58, 276);
    drawAlpha(&senteorgote[x3], 58, 436);
    setbkmode(TRANSPARENT);
    settextcolor(BLACK);
    settextstyle(60, 0, "forte");
    if (choice == 1)  settextcolor(WHITE);
    if (file1name[0] == '$') {
        settextstyle(60, 0, "字魂方方先锋体");
        outtextxy(152, 107, "未命名新存档");
        settextstyle(60, 0, "Forte");
    }
    else {
        outtextxy(152, 107, file1name);
    }
    settextcolor(BLACK);
    if (choice == 2) settextcolor(WHITE);
    if (file2name[0] == '$') {
        settextstyle(60, 0, "字魂方方先锋体");
        outtextxy(152, 266, "未命名新存档");
        settextstyle(60, 0, "Forte");
    }
    else {
        outtextxy(152, 266, file2name);
    }
    settextcolor(BLACK);
    if (choice == 3) settextcolor(WHITE);
    if (file3name[0] == '$') {
        settextstyle(60, 0, "字魂方方先锋体");
        outtextxy(152, 421, "未命名新存档");
        settextstyle(60, 0, "Forte");
    }
    else {
        outtextxy(152, 421, file3name);
    }
    setbkmode(OPAQUE);
}

void switchSceneAtArchive(ExMessage* msg) {
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInrec(msg, 37, 586, 224, 640)) {
            archiveChoice = 100;
        }
        if (isInQua(msg, 0, 72, 816, 20, 826, 200, 0, 205)) { //存在第一个
            if (currentChoose != 1) {
                currentChoose = 1;
                showfilenameArchive(currentChoose);
            }
            archiveChoice = 1;
        }
        if (isInQua(msg, 0, 228, 830, 215, 830, 372, 0, 354)) {
            if (currentChoose != 2) {
                currentChoose = 2;
                showfilenameArchive(currentChoose);
            }
            archiveChoice = 2;
        }
        if (isInQua(msg, 0, 380, 826, 383, 833, 532, 0, 532)) {
            if (currentChoose != 3) {
                currentChoose = 3;
                showfilenameArchive(currentChoose);
            }
            archiveChoice = 3;
        }
        if (isInrec(msg, 912, 259, 1129, 317)) {
            archiveChoice = 30; //LOAD;
        }
        if (isInrec(msg, 892, 370, 1159, 422)) {
            archiveChoice = 40;  //RENAME;
        }
        if (isInrec(msg, 899, 471, 1108, 527)) {
            archiveChoice = 50;  //CLEAR
        }
    }
}

int ifClear = 1;

void clearConfirm(ExMessage* msg) {
    putimage(0, 0, &clearBox);
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInrec(msg, 642, 373, 775, 434)) {
            ifClear = 2;
        }
        else if (isInrec(msg, 800, 378, 904, 437)) {
            ifClear = 0;
        }
    }
}

extern int archiveBack;

void archiveManage() {
	loadimage(&archiveBackground[0], "./picture/file.jpg", getwidth(), getheight());
    loadimage(&archiveBackground[1], "./picture/archiveChoice1.jpg", getwidth(), getheight());
    loadimage(&archiveBackground[2], "./picture/archiveChoice2.jpg", getwidth(), getheight());
    loadimage(&archiveBackground[3], "./picture/archiveChoice3.jpg", getwidth(), getheight());
    loadimage(&backHomeBoxArchive, "./picture/backHome.jpg", getwidth(), getheight());
    loadimage(&clearBox, "./picture/clearConfirm.jpg", getwidth(), getheight());
    loadimage(&senteorgote[0], "./picture/Black.png", 40, 40);
    loadimage(&senteorgote[1], "./picture/White.png", 40, 40);
    loadimage(&homepage, "./picture/home.jpg", getwidth(), getheight());
    currentChoose = 0;
    archiveChoice = 0;
    showfilenameArchive(currentChoose);
    Sleep(100);
    while (1) {
        archiveChoice = 0;
        peekmessage(&msg);
        switchSceneAtArchive(&msg);
        Sleep(10);
        if (archiveChoice == 100) {
            putimage(0, 0, &homepage);
            Sleep(50);
            return;
        }
        if (archiveChoice >= 30 && archiveChoice <= 50 && currentChoose == 0) {
            MessageBox(NULL, "请先选中想要操作的文档", "提示", MB_SYSTEMMODAL);
        }
        if (archiveChoice >= 30 && archiveChoice <= 50 && currentChoose != 0) {
            if (archiveChoice == 30) { //load
                tempplayerSide = playerSide;
                readRecordFile(currentChoose);
                archiveBack = 1;
                return;
            }
            else if (archiveChoice == 40) {
                char s[11];
                InputBox(s, 11, "请为该存档命名（10个字符以内，仅限英文和符号，不包含空格）");
                int temp = playerSide;
                readRecordFile(currentChoose);
                writeRecordFile(currentChoose, s);
                playerSide = temp;
                showfilenameArchive(currentChoose);
                continue;
            }
            else if (archiveChoice == 50) {
                ifClear = 1;
                putimage(0, 0, &clearBox);
                while (1) {
                    peekmessage(&msg);
                    clearConfirm(&msg);
                    if (ifClear == 2) {
                        deleteFile(currentChoose);
                        break;
                    }
                    if (ifClear == 0) {
                        break;
                    }
                }
                showfilenameArchive(currentChoose);
                Sleep(100);
                continue;
            }
        }
	}
}
