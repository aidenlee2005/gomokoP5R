#include<iostream>
#include<easyx.h>
#include<stdio.h>
#include<stdlib.h>
#include<iomanip>
#include<fstream>
#include<Windows.h>
using namespace std;

extern ExMessage msg;
extern char username[15];
extern int music;
extern int soundEffect;
extern int playerSide; //0表示黑方，1表示白方

IMAGE settingbackground;
IMAGE musicIcon[2];
IMAGE soundEffectIcon[2];
IMAGE playerSideIcon[2];
IMAGE quitGamebox;

void showSettingUI() {
	putimage(0, 0, &settingbackground);
	cout << music << ' ' << soundEffect << endl;
	drawAlpha(&musicIcon[music], 286, 332);
	drawAlpha(&soundEffectIcon[soundEffect], 540, 333);
	drawAlpha(&playerSideIcon[playerSide], 804, 340);
	setbkmode(TRANSPARENT);
	settextcolor(BLACK);
	settextstyle(50, 0, "Britannic Bold");
	outtextxy(570, 232, username);
	setbkmode(OPAQUE);
}

int settingOp = 0;

void writeUsername() {
	FILE* fp;
	fp = fopen("./name.txt", "w");
	fprintf(fp, "%s\n", username);
	fprintf(fp, "%d\n", music);
	fprintf(fp, "%d\n",  soundEffect);
	fprintf(fp, "%d\n", playerSide);
	if (fp == NULL) {
		printf("error occurs");
	}
	fclose(fp);
}


void switchSceneAtSetting(ExMessage* msg) {
    if (msg->message == WM_LBUTTONDOWN) {
        if (isInrec(msg, 462, 240, 495, 273)) {
			settingOp = 1;
        }
		if (isInrec(msg, 287, 334, 390, 424)) {
			if (music == 1) {
				mainMenuOff();
				music = 1 - music;
			}
			else {
				music = 1 - music;
				mainMenuOn();
			}
			settingOp = 4;
		}
		if (isInrec(msg, 539, 333, 642, 425)) {
			soundEffect = 1 - soundEffect;
			settingOp = 4;
		}
		if (isInrec(msg, 804, 342, 882, 420)) {
			playerSide = 1 - playerSide;
			settingOp = 4;
		}
		if (isInrec(msg, 638, 570, 828, 627)) {
			settingOp = 2;
		}
		if (isInrec(msg, 876, 576, 1052, 627)) {
			settingOp = 3;
		}
		if (settingOp == 4) {
			writeUsername();
			showSettingUI();
			Sleep(150);
		}
    }
}

int ifQuit = 1;

void quitGame(ExMessage* msg) {
	putimage(0, 0, &quitGamebox);
	if (msg->message == WM_LBUTTONDOWN) {
		if (isInrec(msg, 642, 373, 775, 434)) {
			ifQuit = 2;
		}
		else if (isInrec(msg, 800, 378, 904, 437)) {
			ifQuit = 0;
		}
	}
}

void setting() {
	loadimage(&settingbackground, "./picture/settings.jpg", getwidth(), getheight());
	loadimage(&musicIcon[1], "./picture/musicon.png", 102, 95);
	loadimage(&musicIcon[0], "./picture/musicoff.png", 105, 96);
	loadimage(&soundEffectIcon[1], "./picture/soundon.png", 102, 95);
	loadimage(&soundEffectIcon[0], "./picture/soundoff.png", 102, 95);
	loadimage(&playerSideIcon[1], "./picture/White.png", 80, 80);
	loadimage(&playerSideIcon[0], "./picture/Black.png", 80, 80);
	loadimage(&quitGamebox, "./picture/quitgame.jpg", getwidth(), getheight());
	showSettingUI();
	while (1) {
		settingOp = 0;
		peekmessage(&msg);
		switchSceneAtSetting(&msg);
		Sleep(10);
		if (settingOp == 1) {
			InputBox(username, 15, "请输入您新的昵称（10个字符以内，仅限英文和符号，不包含空格）");
			writeUsername();
			showSettingUI();
			continue;
		}
		if (settingOp == 2) {
			return;
		}
		if (settingOp == 3) {
			ifQuit = 1;
			putimage(0, 0, &backHomeBox);
			while (1) {
				peekmessage(&msg);
				quitGame(&msg);
				if (ifQuit == 2) {
					exit(-1);
				}
				else if (ifQuit == 0) {
					break;
				}
			}
			showSettingUI();
			Sleep(50);
			continue;
		}
	}

}