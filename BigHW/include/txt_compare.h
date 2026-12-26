/* 2353986 „∆”Ó∑∆ ¥Û ˝æ› */
#ifndef TXT_COMPARE_H
#define TXT_COMPARE_H

#include <string>
#include <sstream>
#include <fstream>
#include <memory>
#include <iomanip>
#include <algorithm>
#include <cstring>
#include "../include/class_aat.h"
#include "../include/cmd_console_tools.h"

using namespace std;

struct Tc_Config {
    string trim_type;
    string display_type;
    int line_skip;
    int line_offset;
    int max_diffnum;
    int max_linenum;
    bool ignore_blank;
    bool not_ignore_linefeed;
    bool debug;
};

class txt_compare {
public:
    txt_compare(
        const string& filename1,
        const string& filename2,
        const string& trim_type,
        const string& display_type,
        int line_skip,
        int line_offset,
        int max_diffnum,
        int max_linenum,
        bool ignore_blank,
        bool not_ignore_linefeed,
        bool debug
    );

    txt_compare(
        const string& filename1,
        const string& filename2,
        const Tc_Config& tc_cfg
    );

    txt_compare(
        istringstream&& std_stream,
        istringstream&& stu_stream,
        const Tc_Config& tc_cfg
    );

    int compare();
    void result();
    int get_diff_lines() const;
    bool is_all_match() const;
    string get_result_detail() const;

private:
    unique_ptr<istringstream> p_std_stream_;
    unique_ptr<istringstream> p_stu_stream_;
    bool is_memory_compare_;
    string file1_;
    string file2_;
    string trim_type_;
    string display_type_;
    int line_skip_;
    int line_offset_;
    int max_diffnum_;
    int max_linenum_;
    bool ignore_blank_;
    bool CR_CRLF_not_equal_;
    bool debug_;
    int total_compare_lines_;
    int diff_lines_;
    int max_line_len_;
    bool is_all_match_;
    bool compare_aborted_;
    stringstream result_buf_;

    void read_line_from_memory(istringstream* stream, string& line);
    void printRuler(int len, const int pre_blank);
    unsigned int misMatch(const string& line1, const string& line2);
    void printDiffLine(const string& lineToPrint, const string& lineToCompare);
    int calcSeparatorWidth();
    void skipLines(ifstream& file, int& line_num, bool is_file1);
    void skipBlankLines(ifstream& file, string& line, int& line_num, bool is_file1);
    void trimLine(string& line, const string& trimType);
    void printHexLine(const string& line);
};

inline int compare_memory(
    istringstream&& std_stream,
    istringstream&& stu_stream,
    const Tc_Config& tc_cfg
) {
    txt_compare comparator(move(std_stream), move(stu_stream), tc_cfg);
    comparator.compare();
    return comparator.get_diff_lines();
}

#endif