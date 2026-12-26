/* 2353986 闫宇菲 大数据 */
#include <iomanip>
#include <tchar.h>
#include <string.h>
#include <Windows.h>
#include "../include/cmd_console_tools.h"
#include "90-01-b2-pullze.h"
#include <iostream>
#include <cstdlib>
#include <conio.h>
using namespace std;

void beijing(int s) {
    cct_setcolor(0, 7);

    char g[16][16] = { ' ' };
    int row1[16][9] = { 0 }, row2[16] = { 0 }, col[16][9] = { 0 }, col2[16] = { 0 };
    int W = 0, H = 0, H1 = 0, R1 = 0;

    chushihua(g, s);
    shuchurow(g, s, row1, row2);
    shuchucol(g, s, col, col2);
    ziti(s);//初始化网格，生成行列信息，设置字体等前序工作

    for (int i = 0; i < s; i++) {
        if (col2[i] > H1)
            H1 = col2[i];
    }
    for (int i = 0; i < s; i++) {
        int w = 0;
        if (row2[i] > 0)
            w = 2 * row2[i] + 1;
        else
            w = 2 * row2[i];
        if (w > R1)
            R1 = w;
    }//找出最大的连续数行列值
    shouhang(s, R1);//打印首行
    liexinxi(s, H1, R1, col2, col);//列的连续球数
    liexinxi1(s, R1);//列的字母表示
    for (int i = 0; i < s - 1; i++) {
        cct_gotoxy(R1 + 5, H1 + 4 * i + 7);
        cct_setcolor(15, 0);
        cout << "╠";
        for (int j = 0; j < s - 1; j++)
            cout << "═ ═ ═ ═╬";
        cout << "═ ═ ═ ═" << endl;
        cct_setcolor(0, 7);
    }
    hangxinxi(s, row2, H1, R1, row1, g);
    weihang(s, H1, R1);//最后一行
    cout << endl;
    cout << "                  ";
}