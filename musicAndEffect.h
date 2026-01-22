#include<iostream>
#include<easyx.h>
#include<stdio.h>
#include<stdlib.h>
#include<graphics.h>
#include<mmsystem.h>

#pragma comment(lib,"winmm.lib")

extern int music;
extern int soundEffect;

void mainMenuOn() {
	if (music == 0) {
		return;
	}
	mciSendString("open ./music/main.mp3 alias main", 0, 0, 0);
	mciSendString("play main repeat", 0, 0, 0);
}

void mainMenuOff() {
	if (music == 0) {
		return;
	}
	mciSendString("close main", 0, 0, 0);
}

void gameOn() {
	if (music == 0) {
		return;
	}
	mciSendString("open ./music/game.mp3 alias game", 0, 0, 0);
	mciSendString("play game repeat", 0, 0, 0);
}

void gameOff() {
	if (music == 0) {
		return;
	}
	mciSendString("close game", 0, 0, 0);
}

void winOn() {
	if (music == 0) {
		return;
	}
	mciSendString("open ./music/victory.mp3 alias win", 0, 0, 0);
	mciSendString("play win", 0, 0, 0);
}

void winOff() {
	if (music == 0) {
		return;
	}
	mciSendString("close win", 0, 0, 0);
}

void loseOn() {
	if (music == 0) {
		return;
	}
	mciSendString("open ./music/lose.mp3 alias lose", 0, 0, 0);
	mciSendString("play lose", 0, 0, 0);
}

void loseOff() {
	if (music == 0) {
		return;
	}
	mciSendString("close lose", 0, 0, 0);
}

void drawOn() {
	if (music == 0) {
		return;
	}
	mciSendString("open ./music/draw.mp3 alias draw", 0, 0, 0);
	mciSendString("play draw", 0, 0, 0);
}

void drawOff() {
	if (music == 0) {
		return;
	}
	mciSendString("close draw", 0, 0, 0);
}

void placeOn() {
	if (soundEffect == 1) {
		return;
	}
	mciSendString("close place", 0, 0, 0);
	mciSendString("open ./music/Place.mp3 alias place", 0, 0, 0);
	mciSendString("play place", 0, 0, 0);
}