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
char file1name[11];
char file2name[11];
char file3name[11];
int fileempty[3] = { 0 }; //0为有数据，1为空

extern ExMessage msg;
extern int ifSaveContinue;

IMAGE gameSaveBackground;
IMAGE saveConfirm;
IMAGE senteorgote[2];

int ifSave = 0;

void switchSceneAtGameSave(ExMessage* msg){
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInrec(msg, 37, 586, 224, 640)) {
            ifSave = 100;
        }
        if (isInQua(msg, 0, 72, 816, 20, 826, 200, 0, 205)) { //存在第一个
            ifSave = 1;
        }
        if (isInQua(msg, 0, 228, 830, 215, 830, 372, 0, 354)) {
            ifSave = 2;
        }
        if (isInQua(msg, 0, 380, 826, 383, 833, 532, 0, 532)) {
            ifSave = 3;
        }
    }
}

void showfilename() {
    putimage(0, 0, &gameSaveBackground);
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
    settextstyle(60, 0, "Forte");
    if (file1name[0] == '$') {
        settextstyle(60, 0, "字魂方方先锋体");
        outtextxy(152, 107, "未命名新存档");
        settextstyle(60, 0, "Forte");
    }
    else {
        outtextxy(152, 107, file1name);
    }
    settextcolor(BLACK);
    if (file2name[0] == '$') {
        settextstyle(60, 0, "字魂方方先锋体");
        outtextxy(152, 266, "未命名新存档");
        settextstyle(60, 0, "Forte");
    }
    else {
        outtextxy(152, 266, file2name);
    }
    settextcolor(BLACK);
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

int ifSaveConfirm = 1;

void saveConfirmation(ExMessage* msg) {
    putimage(0, 0, &saveConfirm);
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInrec(msg, 642, 373, 775, 434)) {
            ifSaveConfirm = 2;
        }
        else if (isInrec(msg, 800, 378, 904, 437)) {
            ifSaveConfirm = 0;
        }
    }
}

void Save() {
    loadimage(&saveConfirm, "./picture/SaveConfirm.jpg", getwidth(), getheight());
	loadimage(&gameSaveBackground, "./picture/game-save.jpg", getwidth(), getheight());
    loadimage(&senteorgote[0], "./picture/Black.png", 40, 40);
    loadimage(&senteorgote[1], "./picture/White.png", 40, 40);
    showfilename();
    Sleep(500);
    while (1) {
        ifSave = 0;
        peekmessage(&msg);
        switchSceneAtGameSave(&msg);
        if (ifSave == 100) {
            ifSaveContinue = 1;
            return;
        }
        if (ifSave >= 1 && ifSave <= 3) {
            if (fileempty[ifSave - 1] == 0) {
                ifSaveConfirm = 1;
                putimage(0, 0, &saveConfirm);
                while (1) {
                    peekmessage(&msg);
                    saveConfirmation(&msg);
                    if (ifSaveConfirm == 0) {
                        break;
                    }
                    if (ifSaveConfirm == 2) {
                        char s[11];
                        InputBox(s, 11, "请为该存档命名（10个字符以内，仅限英文和符号，不包含空格）");
                        writeRecordFile(ifSave, s);
                        return;
                    }
                }
                showfilename();
            }
            else {
                char s[11];
                InputBox(s, 11, "请为该存档命名（10个字符以内，仅限英文和符号，不包含空格）");
                writeRecordFile(ifSave, s);
                return;
            }
        }
    }
}