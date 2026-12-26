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
void liexinxi(int s, int H1, int R1, int col2[16], int col[16][9]) {
	for (int i = 0; i < H1; i++) {
		for (int j = 0; j < R1 + 5; j++)
			cout << " ";
		cct_setcolor(15, 0);
		cout << "║";
		for (int j = 0; j < s; j++) {
			int num = col2[j] - H1 + i;
			if (num >= 0) {
				cout << "   " << col[j][num] << (j < s - 1 ? "    " : "   ");
			}
			else
				cout << (j < s - 1 ? "        " : "       ");
		}
		cout << "║ " << endl;
		cct_setcolor(0, 7);
	}
	for (int i = 0; i < R1 + 5; i++) {
		cout << " ";
	}
	cct_setcolor(15, 0);
	cout << "╠";
	for (int i = 0; i < s - 1; i++) {
		cout << "═ ═ ═ ══";
	}
	cout << "═ ═ ═══╣ " << endl;
	cct_setcolor(0, 7);
}
void liexinxi1(int s, int R1) {
	for (int i = 0; i < R1 + 5; i++)
		cout << " ";
	cct_setcolor(15, 0);
	cout << "║";
	for (int i = 0; i < s; i++) {
		cout << "   " << char('a' + i) << (i < s - 1 ? "    " : "   ");
	}
	cout << "║ " << endl;
	cct_setcolor(7, 0);
	cct_setcolor(15, 0);
	cout << "╔";
	for (int i = 0; i < R1; i++) cout << "═";
	cout << "╦═══╬═ ═ ═ ═╦";
	for (int i = 0; i < s - 2; i++) cout << "═ ═ ═ ═╦";
	cout << "═ ═ ═ ═╣ " << endl;
	cct_setcolor(0, 7);
}
void hangxinxi(int s, int row2[16], int H1, int R1, int row1[16][9], char g[16][16]) {
	for (int i = 0; i < s; i++) {
		int n2 = row2[i];
		int w2 = 0;
		if (n2 > 1)
			w2 = 2 * n2 + 1;
		else if (n2 < 0)
			w2 = 0;
		else
			w2 = 2 * n2;
		cct_setcolor(15, 0);
		dingwei(0, H1, i);
		cout << "║";
		shugang(R1);
		dingwei(1, H1, i);
		cout << "║";
		dingwei(2, H1, i);
		cout << "║";
		shugang(R1);
		if (i < s - 1) {
			dingwei(3, H1, i);
			cout << "║";
			for (int j = 0; j < R1; j++)
				cout << " ";
			cout << "║   ";
		}
		cct_gotoxy(1, H1 + 4 * (i + 1) + 1);
		if (n2 <= 1)
			cout << setw(R1 - w2 - 1) << "";
		else
			cout << setw(R1 - w2) << "";
		for (int k = 0; k < row2[i]; k++)
			cout << setw(2) << row1[i][k];
		cout << " ║  ";
		cct_gotoxy(R1 + 4, H1 + 4 * (i + 1) + 1);
		cout << char('A' + i) << "║ ";
		for (int j = 0; j < s + 1; j++) {
			shugang2(R1, j, H1, i, 1);
			shugang2(R1, j, H1, i, 2);
			shugang2(R1, j, H1, i, 0);
		}
		for (int j = 0; j < s - 1; j++) {
			cct_gotoxy(R1 + 8 * s + 5, H1 + 4 * (j + 1) + 3);
			cct_setcolor(15, 0);
			cout << "╣ ";
			cct_setcolor(0, 7);
		}
		qiu(s, g, R1, H1, i);//绘制球
	}
}
void ziti(int s) {
	if (s == 5) {
		cct_setfontsize("新宋体", 24, 11);
		cct_setconsoleborder(100, 30, 100, 30);
	}
	else if (s == 10) {
		cct_setfontsize("新宋体", 16, 7);
		cct_setconsoleborder(200, 60, 200, 60);
	}
	else {
		cct_setfontsize("新宋体", 10, 5);
		cct_setconsoleborder(300, 90, 300, 90);
	}
}
void chushihua(char g[16][16], int s) {
	for (int i = 0; i < s; i++) {
		for (int j = 0; j < s; j++) {
			g[i][j] = ' ';
		}
	}
	int n = (s * s + 1) / 2;
	srand((unsigned int)time(0));
	while (n > 0) {
		int hang = rand() % s, lie = rand() % s;
		if (hang >= 0 && hang < s && lie >= 0 && lie < s) {
			if (g[hang][lie] == ' ') {
				g[hang][lie] = 'O';
				n = n - 1;
			}
		}
	}
}
void shuchurow(char g[16][16], int s, int row1[16][9], int row2[16]) {
	for (int i = 0; i < s; i++) {
		int lian = 0, num = 0;
		for (int j = 0; j < s; j++) {
			if (g[i][j] == 'O') {
				lian++;
			}
			else if (lian > 0) {
				row1[i][num++] = lian;
				lian = 0;
			}
		}
		if (lian > 0)
			row1[i][num++] = lian;
		row2[i] = num;
	}
}
void shuchucol(char g[16][16], int s, int col[16][9], int col2[16]) {
	for (int i = 0; i < s; i++) {
		int lian = 0, num = 0;
		for (int j = 0; j < s; j++) {
			if (g[j][i] == 'O')
				lian++;
			else if (lian > 0) {
				col[i][num++] = lian;
				lian = 0;
			}
		}
		if (lian > 0)
			col[i][num++] = lian;
		col2[i] = num;
	}
}
void shouhang(int s, int R1) {
	for (int i = 0; i < R1 + 5; i++) {
		cout << " ";
	}
	cct_setcolor(15, 0);
	cout << "╔" << "═ ═ ═ ══";
	for (int i = 0; i < s - 2; i++) {
		cout << "═ ═ ═ ══";
	}
	cout << "═ ═ ═ ═╗ " << endl;
	cct_setcolor(0, 7);
}
void weihang(int s, int H1, int R1) {
	cct_setcolor(15, 0);
	cct_gotoxy(0, H1 + 4 * (s + 1) - 1);
	cout << "╚";
	for (int i = 0; i < R1; i++)
		cout << "═";
	cout << "╩═══╩═ ═ ═ ═╩";
	for (int i = 0; i < s - 2; i++)
		cout << "═ ═ ═ ═╩";
	cout << "═ ═ ═ ═╝ " << endl;
	cct_setcolor(0, 7);
}
void dingwei(int n, int H1, int i) {
	cct_gotoxy(0, H1 + 4 * (i + 1) + n);
}
void dingwei2(int R1, int j, int H1, int i, int n) {
	cct_gotoxy(R1 + 8 * j + 5, H1 + 4 * (i + 1) + n);
}
void dingwei3(int R1, int j, int H1, int i, int n) {
	cct_gotoxy(R1 + 8 * (j + 1) - 1, H1 + 4 * (i + 1) + n);
}
void shugang(int R1) {
	for (int j = 0; j < R1; j++)
		cout << " ";
	cout << "║   ║";
}
void shugang2(int R1, int j, int H1, int i, int n) {
	dingwei2(R1, j, H1, i, n);
	cct_setcolor(15, 0);
	cout << "║ ";
	cct_setcolor(0, 7);
}
void qiu(int s, char g[16][16], int R1, int H1, int i) {
	for (int j = 0; j < s; j++) {
		if (g[i][j] == 'O') {
			dingwei3(R1, j, H1, i, 0);
			cct_setcolor(9, 0);
			cout << "╔ ═ ╗ ";
			cct_setcolor(0, 7);
			dingwei3(R1, j, H1, i, 2);
			cct_setcolor(9, 0);
			cout << "╚ ═ ╝ ";
			//cct_setcolor(0, 7);
			cct_setcolor(9, 0);
			dingwei3(R1, j, H1, i, 1);
			cout << "║ 〇║ ";
		}
		else {
			cct_setcolor(15, 0);
			dingwei3(R1, j, H1, i, 0);
			cout << "      ";
			cct_setcolor(0, 7);
			dingwei3(R1, j, H1, i, 2);
			cct_setcolor(15, 0);
			cout << "      ";
			cct_setcolor(0, 7);
			cct_setcolor(15, 0);
			dingwei3(R1, j, H1, i, 1);
			cout << "      ";
		}
	}
}