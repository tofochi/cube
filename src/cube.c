#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "cube.h"


int main() {
    disableCursor();
    printf("\x1b[2J");
    while (1) {
        memset(chBuffer, backgroundAsciiCodes, width * height);
        memset(flBuffer, 0, width * height * sizeof(float));

        for (float cubeX = -cubeWidth; cubeX < cubeWidth; cubeX += incrementSpeed) {
            for (float cubeY = -cubeWidth; cubeY < cubeWidth; cubeY += incrementSpeed) {
                setside(cubeX, cubeY, -cubeWidth, '#');
                setside(cubeWidth, cubeY, cubeX, '$');
                setside(-cubeWidth, cubeY, -cubeX, '~');
                setside(-cubeX, cubeY, cubeWidth, '?');
                setside(cubeX, -cubeWidth, -cubeY, ';');
                setside(cubeX, cubeWidth, cubeY, '+');
            }
        }
        printf("\x1b[H");
        for (int k = 0; k < width * height; k++) {
            putchar(k % width ? chBuffer[k] : 10);
        }
        A += 0.05;
        B += 0.05;
        C += 0.01;
        usleep(16000);
    }
    return 0;
}