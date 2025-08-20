#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>


float  A, B, C;
float  K1 = 40;
float  cubeWidth = 20;
float  flBuffer[160 * 44];
float  incrementSpeed = 0.6;

char   chBuffer[160 * 44];

int    distance = 80;
int    width = 160, height = 44;
int    backgroundAsciiCodes = ' ';


void disableCursor() {
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(handle, &cursorInfo);
}

float xPos(float i, float j, float k) {
    return j * sin(A) * sin(B) * cos(C) - k * cos(A) * sin(B) * cos(C) +
           j * cos(A) * sin(C) + k * sin(A) * sin(C) + i * cos(B) * cos(C);
}

float yPos(float i, float j, float k) {
    return j * cos(A) * cos(C) + k * sin(A) * cos(C) - 
           j * sin(A) * sin(B) * sin(C) + k * cos(A) * sin(B) * sin(C) - 
           i * cos(B) * sin(C);
}

float zPos(float i, float j, float k) {
    return k * cos(A) * cos(B) - j * sin(A) * cos(B) + i * sin(B);
}

void setside(float cubeX, float cubeY, float cubeZ, char ch) {
    float x = xPos(cubeX, cubeY, cubeZ);
    float y = yPos(cubeX, cubeY, cubeZ);
    float z = zPos(cubeX, cubeY, cubeZ) + distance;

    float ooz = 1 / z;
    int xp = (int)(width / 2 + K1 * ooz * x * 2);
    int yp = (int)(height / 2 + K1 * ooz * y);

    int idx = xp + yp * width;
    if (idx >= 0 && idx < width * height) {
        if (ooz > flBuffer[idx]) {
            flBuffer[idx] = ooz;
            chBuffer[idx] = ch;
        }
    }
}