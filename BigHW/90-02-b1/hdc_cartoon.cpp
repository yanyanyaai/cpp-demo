/*2353986 闫宇菲 大数据*/
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <Windows.h>
#include <stdio.h>  
#include <stdlib.h>  
#include <conio.h>  
#include <math.h>
#include <time.h>
#include "../include/cmd_hdc_tools.h"
using namespace std;

const int cheng = RGB(197,122,54);//随时加
const int huang = RGB(200, 155, 74);
const int lan = RGB(45,59,70);
const int bai = RGB(221,220,202);
const int hui = RGB(204, 204, 204);
static void back(const int base_x, const int base_y) {
	hdc_triangle(base_x - 200, 2 * base_y - 100, base_x + 400, 2 * base_y - 100, base_x + 400, 2 * base_y - 700, 1, 1, cheng);
	hdc_triangle(base_x - 200, 2 * base_y - 100, base_x - 200, 2 * base_y - 700, base_x + 400, 2 * base_y - 700, 1, 1, cheng);
	
	hdc_circle(base_x - 200, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 185, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 170, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 165, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 150, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 135, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 120, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 105, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 90, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 75, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 60, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 45, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 30, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x - 15, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 15, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 30, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 45, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 60, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 75, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 90, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 105, 2 * base_y -700, 10, 1, 2, cheng);
	hdc_circle(base_x + 120, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 135, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 150, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 165, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 180, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 195, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 210, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 225, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 240, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 255, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 270, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 285, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 300, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 315, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 330, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 345, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 360, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 375, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 390, 2 * base_y - 700, 10, 1, 2, cheng);
	hdc_circle(base_x + 400, 2 * base_y - 700, 10, 1, 2, cheng);

	hdc_circle(base_x - 200, 2 * base_y - 685, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 670, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 655, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 640, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 625, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 610, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 595, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 580, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 565, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 550, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 535, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 520, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 505, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 490, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 475, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 460, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 445, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 430, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 415, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 400, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 385, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 370, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 355, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 340, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 325, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 310, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 295, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 280, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 265, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 250, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 235, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 220, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 205, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 190, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 175, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 160, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 145, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 130, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 115, 10, 1, 2, cheng);
	hdc_circle(base_x - 200, 2 * base_y - 100, 10, 1, 2, cheng);

}
static void tou(const int base_x, const int base_y) {
	hdc_ellipse(base_x + 200, 2 * base_y - 400, 250, 210, 0, 1, 2, bai);
	hdc_circle(base_x + 290, 2 * base_y - 400, 49, 1, 2, huang);
	hdc_ellipse(base_x+100, 2 * base_y - 410, 27, 31, -5, 1, 2, lan);
	hdc_ellipse(base_x + 250, 2 * base_y - 410, 27, 31, -5, 1, 2, lan);

	hdc_rectangle(base_x + 110, 2 * base_y -300, 320, 250, -3, 1, 2, bai);
	hdc_circle(base_x + 400, 2 * base_y - 120, 70, 1, 2, huang);
	hdc_circle(base_x + 400, 2 * base_y - 190, 40, 1, 2, lan);
}
static void huzi(const int base_x, const int base_y) {
	hdc_rectangle(base_x + 152, 2 * base_y - 370, 54, 15, -5, 1, 2, lan);
	hdc_circle(base_x + 152, 2 * base_y - 363, 8, 1, 2, lan);
	hdc_circle(base_x + 209, 2 * base_y - 367, 8, 1, 2, lan);

	hdc_rectangle(base_x-5, 2 * base_y - 370, 54, 15, 0, 1, 2, lan);
	hdc_circle(base_x -5, 2 * base_y - 362,8, 1, 2, lan);
	hdc_circle(base_x +49, 2 * base_y - 362, 8, 1, 2,lan);

	hdc_rectangle(base_x-5, 2 * base_y-400, 54, 15, 5, 1, 2, lan);
	hdc_circle(base_x -5, 2 * base_y -393, 8, 1, 2, lan);
	hdc_circle(base_x +49, 2 * base_y - 389, 8, 1, 2, lan);

	hdc_rectangle(base_x+305, 2 * base_y -400, 54, 15, -3, 1, 2, lan);
	hdc_circle(base_x + 305, 2 * base_y - 393, 8, 1, 2, lan);
	hdc_circle(base_x + 359, 2 * base_y - 396, 8, 1, 2, lan);

	hdc_rectangle(base_x +305, 2 * base_y - 370, 54, 15, 5, 1, 2, lan);
	hdc_circle(base_x + 305, 2 * base_y - 363, 8, 1, 2, lan);
	hdc_circle(base_x + 359, 2 * base_y - 359, 8, 1, 2, lan);

}
static void erduo(const int base_x, const int base_y) {
	hdc_sector(base_x + 400, 2 * base_y - 500, 130, 270, 360, 1, 2, bai);
	hdc_rectangle(base_x - 5, 2 * base_y - 600, 130, 130, 12, 1, 2, bai);
}
static void back1(const int base_x, const int base_y) {//只补右下
	hdc_rectangle(base_x + 400, 2 * base_y - 700, 100, 600,0, 1, 2, hui);
	hdc_rectangle(base_x -200, 2 * base_y - 100, 700, 60, 0, 1, 2, hui);
}
void hdc_draw_cartoon_2353986(const int base_x, const int base_y) {
	hdc_cls();
	back(base_x, base_y);
	tou(base_x, base_y);
	erduo(base_x, base_y);
	huzi(base_x, base_y);
	back1(base_x, base_y);
}