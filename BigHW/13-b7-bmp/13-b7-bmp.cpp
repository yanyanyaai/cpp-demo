/* 2353986 闫宇菲 大数据 */
#include <iostream>
#include <iomanip>  //用于debug信息打印时的格式
#include <fstream>
//不再允许加入任何头文件，特别是<Windows.h>/<Wingdi.h>，查到就是0分甚至是倒扣-20 ！！！
using namespace std;

#include "13-b7-bmp.h"

int bitmap::calculatelinebyte(int width, int bitcount) {
    int totalBitsPerLine = width * bitcount;
    int byteperline = (totalBitsPerLine + 7) / 8;
    int result = (byteperline + 3) / 4 * 4;
    return result;
}
void bitmap::releaseresourse() {
    if (colortable != NULL) {
        delete[] colortable;
        colortable = NULL;
    }
    if (data != NULL) {
        delete[] data;
        data = NULL;
    }
}
void bitmap::zhuan(int angle, int& x, int& y, int width, int height)const {
    int x0 = x, y0 = y;
    switch (angle) {
    case 90:
        x = y0;
        y = width - 1 - x0;
        break;
    case 180:
        x = width - 1 - x0;
        y = height - 1 - y0;
        break;
    case 270:
        x = height - 1 - y0;
        y = x0;
        break;
    default:
        break;
    }
}
void bitmap::mirror(int& x, int width) const {
    x = width - 1 - x;
}
void bitmap::getrgb(int x, int y, unsigned char& r, unsigned char& g, unsigned char& b) const {
    int count = header2.bitcount;
    int width = header2.biwidth;
    int height = header2.biheight;
    int posy = 0;
    if (header2.biheight > 0) {
        posy = header2.biheight - 1 - y;
    }
    else {
        posy = y;
    }
    unsigned char* lineaddr = data + posy * linebyte;
    switch (count) {
    case 24: {
        int pos = 3 * x;
        b = lineaddr[pos];
        g = lineaddr[pos + 1];
        r = lineaddr[pos + 2];
        break;
    }
    case 32: {
        int pos = 4 * x;
        b = lineaddr[pos];
        g = lineaddr[pos + 1];
        r = lineaddr[pos + 2];
        break;
    }
    case 8: {
        unsigned char index = lineaddr[x];
        r = colortable[index].red;
        g = colortable[index].green;
        b = colortable[index].blue;
        break;
    }
    case 4: {
        int bytepos = x / 2;
        unsigned char bytedata = lineaddr[bytepos];
        unsigned char index = (x % 2 == 0) ? (bytedata >> 4) : (bytedata & 0x0F);
        r = colortable[index].red;
        g = colortable[index].green;
        b = colortable[index].blue;
        break;
    }
    case 1: {
        int bytepos = x / 8;
        unsigned char bytedata = lineaddr[bytepos];
        unsigned char bitpos = 7 - (x % 8);
        unsigned char index = (bytedata >> bitpos) & 0x01;
        r = colortable[index].red;
        g = colortable[index].green;
        b = colortable[index].blue;
        break;
    }
    default:
        r = g = b = 0;
        break;
    }
}
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：is_debug，用于查看调试信息，不需要实现（或者按自己的方式实现，对debug的输出不做要求）
            其余内容按需补充
***************************************************************************/
bitmap::bitmap(const char* const filename, const bool is_debug) :is_debug(is_debug)
{
    memset(&header1, 0, sizeof(fileheader));
    memset(&header2, 0, sizeof(bmpinfoheader));
    linebyte = 0;
    colortable = NULL;
    data = NULL;
    isopen = false;
    ifstream file(filename, ios::in | ios::binary);
    if (!file.is_open()) {
        if (is_debug)
            cout << "文件打开失败" << endl;
        return;
    }
    file.read(reinterpret_cast<char*>(&header1), sizeof(fileheader));
    if (header1.bftype[0] != 'B' || header1.bftype[1] != 'M') {
        if (is_debug)
            cout << "不是BMP格式文件" << endl;
        file.close();
        return;
    }
    file.read(reinterpret_cast<char*>(&header2), sizeof(bmpinfoheader));
    int colorcount1 = 0;
    switch (header2.bitcount) {
    case 1:colorcount1 = 2; break;
    case 4:colorcount1 = 16; break;
    case 8:colorcount1 = 256; break;
    default:colorcount1 = 0; break;
    }
    if (colorcount1 > 0) {
        colortable = new rgbed[colorcount1];
        file.read(reinterpret_cast<char*>(colortable), colorcount1 * sizeof(rgbed));
    }
    linebyte = calculatelinebyte(header2.biwidth, header2.bitcount);
    int datasize = linebyte * abs(header2.biheight);
    data = new unsigned char[datasize];
    file.seekg(header1.bfoffbits, ios::beg);
    file.read(reinterpret_cast<char*>(data), datasize);
    isopen = true;
    if (is_debug) {
        cout << "读取成功" << endl;
    }
}
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：按需补充
***************************************************************************/
bitmap::~bitmap()
{
    releaseresourse();
}
int bitmap::show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
    void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const {
    if (!isopen || draw_point == NULL) {
        return -1;
    }
    int owidth = header2.biwidth;
    int oheight = header2.biheight;
    int zhuanwidth = owidth;
    int zhuanheight = oheight;
    if (angle == 90 || angle == 270) {
        zhuanwidth = oheight;
        zhuanheight = owidth;
    }
    for (int y = 0; y < oheight; y++) {
        for (int x = 0; x < owidth; x++) {
            int x1 = x;
            int y1 = y;
            if (is_mirror) {
                mirror(x1, owidth);
            }
            zhuan(angle, x1, y1, owidth, oheight);
            if (x1 < 0 || x1 >= zhuanwidth || y1 < 0 || y1 >= zhuanheight) {
                continue;
            }
            unsigned char r, g, b;
            getrgb(x, y, r, g, b);
            int x2 = top_left_x + x1;
            int y2 = top_left_y + y1;
            draw_point(x2, y2, r, g, b);
        }
    }
    return 0;
}
//按需增加内容