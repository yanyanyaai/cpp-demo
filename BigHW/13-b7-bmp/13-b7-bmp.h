/* 2353986 闫宇菲 大数据 */
#pragma once

//不允许加入任何头文件，特别是<Windows.h>/<Wingdi.h>，查到就是0分甚至是倒扣-20 ！！！

//关于BMP的微软官方文档：
// https://learn.microsoft.com/zh-cn/windows/win32/api/wingdi/ns-wingdi-bitmap

//自行查阅相关资料，了解下面这几个预编译命令的作用，看能否给你的作业带来方便！！！
//#pragma pack(show) //以警告信息的形式显示当前字节对齐的值
//#pragma pack(push) //将当前字节对齐值压入编译器栈的栈顶
//#pragma pack(push, 4) //将当前字节对齐值压入编译器栈的栈顶，然后再将4设置当前值
//#pragma pack(pop)  //将编译器栈栈顶的字节对齐值弹出并设置为当前值
//#pragma pack() //不带参数是恢复默认值

//允许定义其它需要的结构体（类）、常量、常变量等
#pragma pack(push,1)
struct fileheader {
    unsigned char bftype[2];
    unsigned int bfsize;
    unsigned short bfreserved1;
    unsigned short bfreserved2;
    unsigned int bfoffbits;
};
struct bmpinfoheader {
    unsigned int bisize;
    int biwidth;
    int biheight;
    unsigned short biplanes;
    unsigned short bitcount;
    unsigned int compression;
    unsigned int bisizeimage;
    int xfen;
    int yfen;
    unsigned int biclrused;
    unsigned int biclrused2;
};
struct rgbed {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char rgbreserved;
};
#pragma pack(pop) 
class bitmap {
private:
    const bool is_debug;
    fileheader header1;
    bmpinfoheader header2;
    rgbed* colortable;
    unsigned char* data;
    int linebyte;
    bool isopen;
    int calculatelinebyte(int width, int bitcount);
    void releaseresourse();
    void zhuan(int angle, int& x, int& y, int width, int height) const;
    void mirror(int& x, int width) const;
    void getrgb(int x, int y, unsigned char& r, unsigned char& g, unsigned char& b) const;
    /* 自行添加你需要的数据成员及成员函数，不限制数量 */
public:
    /* 公有部分不允许添加任何内容 */
    bitmap(const char* const filename, const bool is_debug);
    ~bitmap();
    int show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
        void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const;
};