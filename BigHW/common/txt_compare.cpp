/* 2353986 闫宇菲 大数据 */
#define _CRT_SECURE_NO_WARNINGS
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <iostream>
#include "../include/class_aat.h"
#include "../include/cmd_console_tools.h"
#include "../include/txt_compare.h"

using namespace std;

txt_compare::txt_compare(
    const string& filename1,
    const string& filename2,
    const Tc_Config& tc_cfg
) {
    file1_ = filename1;
    file2_ = filename2;
    trim_type_ = tc_cfg.trim_type.empty() ? "none" : tc_cfg.trim_type;
    display_type_ = tc_cfg.display_type.empty() ? "none" : tc_cfg.display_type;
    line_skip_ = tc_cfg.line_skip;
    line_offset_ = tc_cfg.line_offset;
    max_diffnum_ = tc_cfg.max_diffnum;
    max_linenum_ = tc_cfg.max_linenum;
    ignore_blank_ = tc_cfg.ignore_blank;
    CR_CRLF_not_equal_ = tc_cfg.not_ignore_linefeed;
    debug_ = tc_cfg.debug;
    total_compare_lines_ = 0;
    diff_lines_ = 0;
    max_line_len_ = 0;
    is_all_match_ = true;
    compare_aborted_ = false;
    result_buf_.str("");
    is_memory_compare_ = false;
    p_std_stream_ = nullptr;
    p_stu_stream_ = nullptr;
    max_line_len_ = CR_CRLF_not_equal_ ? 1024 : 512;
}

txt_compare::txt_compare(
    istringstream&& std_stream,
    istringstream&& stu_stream,
    const Tc_Config& tc_cfg
) {
    file1_ = "";
    file2_ = "";
    trim_type_ = tc_cfg.trim_type.empty() ? "none" : tc_cfg.trim_type;
    display_type_ = tc_cfg.display_type.empty() ? "none" : tc_cfg.display_type;
    line_skip_ = tc_cfg.line_skip;
    line_offset_ = tc_cfg.line_offset;
    max_diffnum_ = tc_cfg.max_diffnum;
    max_linenum_ = tc_cfg.max_linenum;
    ignore_blank_ = tc_cfg.ignore_blank;
    CR_CRLF_not_equal_ = tc_cfg.not_ignore_linefeed;
    debug_ = tc_cfg.debug;
    total_compare_lines_ = 0;
    diff_lines_ = 0;
    max_line_len_ = CR_CRLF_not_equal_ ? 1024 : 512;
    is_all_match_ = true;
    compare_aborted_ = false;
    result_buf_.str("");
    p_std_stream_ = make_unique<istringstream>(move(std_stream));
    p_stu_stream_ = make_unique<istringstream>(move(stu_stream));
    is_memory_compare_ = true;
    if (display_type_ == "none") debug_ = false;
}

txt_compare::txt_compare(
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
) : file1_(filename1),
file2_(filename2),
trim_type_(trim_type.empty() ? "none" : trim_type),
display_type_(display_type.empty() ? "none" : display_type),
line_skip_(line_skip),
line_offset_(line_offset),
max_diffnum_(max_diffnum),
max_linenum_(max_linenum),
ignore_blank_(ignore_blank),
CR_CRLF_not_equal_(not_ignore_linefeed),
debug_(debug),
total_compare_lines_(0),
diff_lines_(0),
max_line_len_(0),
is_all_match_(true),
compare_aborted_(false),
is_memory_compare_(false),
p_std_stream_(nullptr),
p_stu_stream_(nullptr) {
    max_line_len_ = CR_CRLF_not_equal_ ? 1024 : 512;
}

void txt_compare::printRuler(int len, const int pre_blank) {
    len = (len / 10 + 1) * 10;
    if (len == 0) len = 10;
    cout << setfill(' ') << setw(pre_blank) << "";
    cout << setfill('-') << setw(len) << "" << endl;
    cout << setfill(' ') << setw(pre_blank) << "";
    cout << setfill(' ') << left;
    for (int i = 0; i < len; i += 10)
        cout << setw(10) << i / 10 % 10;
    cout << right << endl;
    cout << setfill(' ') << setw(pre_blank) << "";
    for (int i = 0; i < len; i += 10)
        for (int j = 0; j < 10; j++)
            cout << j;
    cout << endl;
    cout << setfill(' ') << setw(pre_blank) << "";
    cout << setfill('-') << setw(len) << "" << setfill(' ') << endl;
}

unsigned int txt_compare::misMatch(const string& l1, const string& l2) {
    unsigned int pos = 0;
    for (; pos < l1.length() && pos < l2.length(); pos++) {
        if (l1[pos] != l2[pos]) break;
    }
    pos = (pos == l1.length() && pos == l2.length()) ? 0 : pos + 1;
    return pos;
}

void txt_compare::printDiffLine(const string& print_line, const string& cmp_line) {
    unsigned int i = 0;
    char ch;
    bool is_cn_char = false;
    if (print_line.length() == 0) {
        cct_setcolor(COLOR_HYELLOW, COLOR_HRED);
        cout << "<EMPTY>";
        cct_setcolor();
        return;
    }
    for (; i < print_line.length() && i < cmp_line.length(); i++) {
        if (print_line[i] != cmp_line[i])
            cct_setcolor(COLOR_HYELLOW, COLOR_HRED);
        ch = print_line[i];
        if (ch == '\r' || ch == '\n' || ch == '\v' || ch == '\b' || ch == '\a')
            ch = 'X';
        if (is_cn_char) {
            cout << print_line[i - 1];
            is_cn_char = false;
            cout << ch;
        }
        else if (ch < 0)
            is_cn_char = true;
        else
            cout << ch;
        cct_setcolor();
    }
    cct_setcolor(COLOR_HYELLOW, COLOR_HRED);
    for (; i < print_line.length(); i++) {
        ch = print_line[i];
        if (ch == '\r' || ch == '\n' || ch == '\v' || ch == '\b' || ch == '\a')
            ch = 'X';
        if (is_cn_char) {
            cout << print_line[i - 1];
            is_cn_char = false;
            cout << ch;
        }
        else if (ch < 0)
            is_cn_char = true;
        else
            cout << ch;
    }
    cct_setcolor();
}

int txt_compare::calcSeparatorWidth() {
    int sep_width = (max_line_len_ / 10 + 1) * 10 + 8 + 2;
    if (display_type_ == "detailed" && sep_width < 80)
        sep_width = 80;
    return sep_width;
}

void txt_compare::skipLines(ifstream& f, int& line_num, bool is_f1) {
    string line;
    int skip_cnt = line_skip_;
    while (skip_cnt--) {
        getline(f, line);
        if (trim_type_ != "none")
            trimLine(line, trim_type_);
        if (ignore_blank_)
            skipBlankLines(f, line, line_num, is_f1);
        line_num++;
    }
}

void txt_compare::skipBlankLines(ifstream& f, string& line, int& line_num, bool is_f1) {
    while (line.empty() && !f.eof()) {
        line_num++;
        getline(f, line);
        if (trim_type_ != "none")
            trimLine(line, trim_type_);
    }
}

void txt_compare::trimLine(string& line, const string& trim_mode) {
    if (trim_mode == "left" || trim_mode == "all")
        line.erase(0, line.find_first_not_of(" \t\r"));
    if (trim_mode == "right" || trim_mode == "all") {
        size_t last_valid = line.find_last_not_of(" \t\r");
        if (last_valid != string::npos)
            line.erase(last_valid + 1);
        else
            line.clear();
    }
}

void txt_compare::printHexLine(const string& line) {
    const int hex_line_width = 51;
    stringstream in;
    in << line;
    char buf[16];
    int line_cnt = 0;
    cout << hex;
    do {
        in.read(buf, 16);
        int read_len = (int)in.gcount();
        if (read_len == 0)
            break;
        cout << setw(8) << setfill('0') << line_cnt << " : ";
        line_cnt += 16;
        for (int i = 0; i < read_len; i++) {
            if (i == 8)
                cout << "- ";
            cout << setw(2) << (int)(unsigned char)buf[i] << ' ';
        }
        cout << setfill(' ') << setw(hex_line_width - 3 * read_len - 2 * (read_len > 8)) << "";
        for (int i = 0; i < read_len; i++) {
            if (buf[i] == ' ' || !(buf[i] >= '!' && buf[i] <= '~')) {
                cout << '.';
            }
            else {
                cout << buf[i];
            }
        }
        cout << endl;
    } while (in.good());
    cout << dec;
}

void txt_compare::read_line_from_memory(istringstream* stream, string& line) {
    if (!stream || !stream->good()) {
        line.clear();
        return;
    }
    getline(*stream, line);
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
}

int txt_compare::compare() {
    ifstream f1, f2;
    if (!is_memory_compare_) {
        if (CR_CRLF_not_equal_) {
            f1.open(file1_.c_str(), ios::in | ios::binary);
            f2.open(file2_.c_str(), ios::in | ios::binary);
        }
        else {
            f1.open(file1_.c_str(), ios::in);
            f2.open(file2_.c_str(), ios::in);
        }
        if (!f1) {
            result_buf_ << "第1个文件[" << file1_ << "]无法打开." << endl;
            return 0;
        }
        if (!f2) {
            result_buf_ << "第2个文件[" << file2_ << "]无法打开." << endl;
            return 0;
        }
    }

    string l1, l2;
    if (is_memory_compare_) {
        if (!p_std_stream_ || !p_stu_stream_) {
            result_buf_ << "内存流指针为空!" << endl;
            return 0;
        }
        istringstream temp1(p_std_stream_->str());
        istringstream temp2(p_stu_stream_->str());
        string temp_line;
        while (getline(temp1, temp_line))
            max_line_len_ = max(max_line_len_, (int)temp_line.length());
        while (getline(temp2, temp_line))
            max_line_len_ = max(max_line_len_, (int)temp_line.length());
        p_std_stream_->clear();
        p_std_stream_->seekg(0, ios::beg);
        p_stu_stream_->clear();
        p_stu_stream_->seekg(0, ios::beg);
    }
    else {
        while (!f1.eof()) { getline(f1, l1); max_line_len_ = max(max_line_len_, (int)l1.length()); }
        while (!f2.eof()) { getline(f2, l2); max_line_len_ = max(max_line_len_, (int)l2.length()); }
        f1.clear(); f2.clear();
        f1.seekg(0, ios::beg); f2.seekg(0, ios::beg);
    }

    int ln1 = 0, ln2 = 0, cmp_cnt = 0;
    unsigned diff_pos;
    int sep_width = calcSeparatorWidth();
    if ((display_type_ == "normal" || display_type_ == "detailed") || debug_) {
        cout << "比较结果输出：" << endl;
        cout << setfill('=') << setw(sep_width) << "" << setfill(' ') << endl;
    }

    if (line_skip_ > 0) {
        if (is_memory_compare_) {
            string temp;
            for (int i = 0; i < line_skip_; i++) {
                read_line_from_memory(p_std_stream_.get(), temp);
                read_line_from_memory(p_stu_stream_.get(), temp);
                ln1++; ln2++;
            }
        }
        else {
            skipLines(f1, ln1, true);
            skipLines(f2, ln2, false);
        }
    }

    if (line_offset_ != 0) {
        int offset = line_offset_;
        if (offset < 0) {
            while (offset++) {
                if (is_memory_compare_) read_line_from_memory(p_std_stream_.get(), l1);
                else getline(f1, l1);
                ln1++;
                if (trim_type_ != "none") trimLine(l1, trim_type_);
                if (ignore_blank_) {
                    if (is_memory_compare_) {
                        while (l1.empty() && !p_std_stream_->eof()) {
                            ln1++;
                            read_line_from_memory(p_std_stream_.get(), l1);
                            if (trim_type_ != "none") trimLine(l1, trim_type_);
                        }
                    }
                    else skipBlankLines(f1, l1, ln1, true);
                }
            }
        }
        else {
            while (offset--) {
                if (is_memory_compare_) read_line_from_memory(p_stu_stream_.get(), l2);
                else getline(f2, l2);
                ln2++;
                if (trim_type_ != "none") trimLine(l2, trim_type_);
                if (ignore_blank_) {
                    if (is_memory_compare_) {
                        while (l2.empty() && !p_stu_stream_->eof()) {
                            ln2++;
                            read_line_from_memory(p_stu_stream_.get(), l2);
                            if (trim_type_ != "none") trimLine(l2, trim_type_);
                        }
                    }
                    else skipBlankLines(f2, l2, ln2, false);
                }
            }
        }
    }

    while (true) {
        ln1++; ln2++;
        bool eof1 = is_memory_compare_ ? p_std_stream_->eof() : f1.eof();
        bool eof2 = is_memory_compare_ ? p_stu_stream_->eof() : f2.eof();
        if (eof1 && eof2) break;
        if (max_diffnum_ > 0 && diff_lines_ >= max_diffnum_) {
            compare_aborted_ = true;
            break;
        }
        if (max_linenum_ > 0 && cmp_cnt >= max_linenum_) break;

        if (is_memory_compare_) {
            read_line_from_memory(p_std_stream_.get(), l1);
            read_line_from_memory(p_stu_stream_.get(), l2);
        }
        else {
            if (!eof1) getline(f1, l1); else l1.clear();
            if (!eof2) getline(f2, l2); else l2.clear();
        }

        if (trim_type_ != "none") {
            trimLine(l1, trim_type_);
            trimLine(l2, trim_type_);
        }

        if (ignore_blank_) {
            if (is_memory_compare_) {
                while (l1.empty() && !p_std_stream_->eof()) {
                    ln1++;
                    read_line_from_memory(p_std_stream_.get(), l1);
                    if (trim_type_ != "none") trimLine(l1, trim_type_);
                }
                while (l2.empty() && !p_stu_stream_->eof()) {
                    ln2++;
                    read_line_from_memory(p_stu_stream_.get(), l2);
                    if (trim_type_ != "none") trimLine(l2, trim_type_);
                }
            }
            else {
                skipBlankLines(f1, l1, ln1, true);
                skipBlankLines(f2, l2, ln2, false);
            }
        }

        if ((ignore_blank_ && l1.empty() && l2.empty()) || (eof1 && eof2)) continue;
        cmp_cnt++; total_compare_lines_++;
        diff_pos = misMatch(l1, l2);

        if (diff_pos != 0) {
            diff_lines_++; is_all_match_ = false;
            if ((display_type_ == "normal" || display_type_ == "detailed") || debug_) {
                cout << "第[" << ln1 << " / " << ln2 << "]行 - ";
                if (diff_pos > l1.length()) cout << "文件2的尾部有多余字符：" << endl;
                else if (diff_pos > l2.length()) cout << "文件1的尾部有多余字符：" << endl;
                else cout << "第[" << diff_pos - 1 << "]个字符开始有差异：" << endl;
                if (display_type_ == "detailed") printRuler(max(l1.length(), l2.length()), 8);
                bool eof1_flag = is_memory_compare_ ? p_std_stream_->eof() : f1.eof();
                bool eof2_flag = is_memory_compare_ ? p_stu_stream_->eof() : f2.eof();
                cout << "文件1 : ";
                if (!eof1_flag || !l1.empty()) printDiffLine(l1, l2);
                cout << (eof1_flag ? "<EOF>" : "<CR>") << endl;
                cout << "文件2 : ";
                if (!eof2_flag || !l2.empty()) printDiffLine(l2, l1);
                cout << (eof2_flag ? "<EOF>" : "<CR>") << endl;
                if (display_type_ == "detailed") {
                    cout << "文件1(HEX) : " << endl;
                    if (l1.length()) printHexLine(l1);
                    else if (!eof1_flag) cout << "<EMPTY>" << endl;
                    else cout << "<EOF>" << endl;
                    cout << "文件2(HEX) : " << endl;
                    if (l2.length()) printHexLine(l2);
                    else if (!eof2_flag) cout << "<EMPTY>" << endl;
                    else cout << "<EOF>" << endl;
                }
                cout << endl;
            }
        }
        else if (eof1 ^ eof2) {
            bool only_blank = true;
            if (ignore_blank_) {
                string temp1 = l1, temp2 = l2;
                if (is_memory_compare_) {
                    while (!p_std_stream_->eof()) {
                        read_line_from_memory(p_std_stream_.get(), temp1);
                        trimLine(temp1, trim_type_);
                        if (!temp1.empty()) { only_blank = false; break; }
                    }
                    if (only_blank) {
                        while (!p_stu_stream_->eof()) {
                            read_line_from_memory(p_stu_stream_.get(), temp2);
                            trimLine(temp2, trim_type_);
                            if (!temp2.empty()) { only_blank = false; break; }
                        }
                    }
                }
                else {
                    while (!f1.eof()) {
                        getline(f1, temp1);
                        trimLine(temp1, trim_type_);
                        if (!temp1.empty()) { only_blank = false; break; }
                    }
                    if (only_blank) {
                        while (!f2.eof()) {
                            getline(f2, temp2);
                            trimLine(temp2, trim_type_);
                            if (!temp2.empty()) { only_blank = false; break; }
                        }
                    }
                }
                if (only_blank) break;
            }
            diff_lines_++; is_all_match_ = false;
            if ((display_type_ == "normal" || display_type_ == "detailed") || debug_) {
                cout << "第[" << ln1 << " / " << ln2 << "]行 - ";
                if (eof1) cout << "文件1已结束/文件2仍有内容：" << endl;
                else cout << "文件1仍有内容/文件2已结束：" << endl;
                if (display_type_ == "detailed") printRuler(max(l1.length(), l2.length()), 8);
                cout << "文件1 : ";
                if (!eof1 || !l1.empty()) printDiffLine(l1, l2);
                cout << (eof1 ? "<EOF>" : "<CR>") << endl;
                cout << "文件2 : ";
                if (!eof2 || !l2.empty()) printDiffLine(l2, l1);
                cout << (eof2 ? "<EOF>" : "<CR>") << endl;
                if (display_type_ == "detailed") {
                    cout << "文件1(HEX) : " << endl;
                    if (l1.length()) printHexLine(l1);
                    else if (!eof1) cout << "<EMPTY>" << endl;
                    else cout << "<EOF>" << endl;
                    cout << "文件2(HEX) : " << endl;
                    if (l2.length()) printHexLine(l2);
                    else if (!eof2) cout << "<EMPTY>" << endl;
                    else cout << "<EOF>" << endl;
                }
                cout << endl;
                break;
            }
        }

        if (diff_pos == 0) {
            if ((display_type_ == "detailed" || display_type_ == "normal") && eof1 && eof2) break;
            else if ((display_type_ == "detailed" || display_type_ == "normal") && (eof1 || eof2)) {
                bool eof1_flag = eof1, eof2_flag = eof2;
                string temp_l1 = l1, temp_l2 = l2;
                if (eof1_flag && is_memory_compare_) read_line_from_memory(p_stu_stream_.get(), temp_l2);
                else if (eof1_flag) getline(f2, temp_l2);
                if (eof2_flag && is_memory_compare_) read_line_from_memory(p_std_stream_.get(), temp_l1);
                else if (eof2_flag) getline(f1, temp_l1);

                if ((ignore_blank_ || trim_type_ == "all" || trim_type_ == "right") && temp_l1.empty() && temp_l2.empty()) break;
                if ((eof1_flag && f2.eof() && is_all_match_ && temp_l2.empty()) || (eof2_flag && f1.eof() && is_all_match_ && temp_l1.empty())) {
                    cout << (eof1_flag ? "文件1已结束/文件2仍有内容." : "文件1仍有内容/文件2已结束.") << endl << endl;
                    diff_lines_++; is_all_match_ = false;
                    break;
                }

                cout << "第[" << ln1 << " / " << ln2 << "]行 - ";
                if (eof1_flag) cout << "文件1已结束/文件2仍有内容：" << endl;
                else cout << "文件1仍有内容/文件2已结束：" << endl;
                if (display_type_ == "detailed") printRuler(max(l1.length(), l2.length()), 8);
                cout << "文件1 : ";
                if (!eof1_flag || !l1.empty()) printDiffLine(l1, l2);
                cout << (eof1_flag ? "<EOF>" : "<CR>") << endl;
                cout << "文件2 : ";
                if (!eof2_flag || !l2.empty()) printDiffLine(l2, l1);
                cout << (eof2_flag ? "<EOF>" : "<CR>") << endl;
                if (display_type_ == "detailed") {
                    cout << "文件1(HEX) : " << endl;
                    if (l1.length()) printHexLine(l1);
                    else if (!eof1_flag) cout << "<EMPTY>" << endl;
                    else cout << "<EOF>" << endl;
                    cout << "文件2(HEX) : " << endl;
                    if (l2.length()) printHexLine(l2);
                    else if (!eof2_flag) cout << "<EMPTY>" << endl;
                    else cout << "<EOF>" << endl;
                }
                cout << endl;
                diff_lines_++; is_all_match_ = false;
                break;
            }
        }
        else if (diff_pos != 0 && (eof1 || eof2)) break;
    }
    if ((display_type_ == "normal" || display_type_ == "detailed") || debug_) {
        if (is_all_match_) cout << "在指定检查条件下完全一致." << endl;
        else {
            cout << setfill('=') << setw(sep_width) << "" << setfill(' ') << endl;
            cout << "在指定检查条件下共" << diff_lines_ << "行有差异";
            if (compare_aborted_) cout << "[已到设定的最大差异值]";
            cout << "." << endl;
            cout << "阅读提示：" << endl;
            cout << "\t1、空行用<EMPTY>标出" << endl;
            cout << "\t2、文件结束用<EOF>标出" << endl;
            cout << "\t3、两行相同列位置的差异字符用亮色标出" << endl;
            cout << "\t4、每行中的CR/LF/VT/BS/BEL用X标出(方便看清隐含字符)" << endl;
            cout << "\t5、每行尾的多余的字符用亮色标出，CR/LF/VT/BS/BEL用亮色X标出(方便看清隐含字符)" << endl;
            cout << "\t6、每行最后用<CR>标出(方便看清隐含字符)" << endl;
            cout << "\t7、中文因为编码问题，差异位置可能报在后半个汉字上，但整个汉字都亮色标出" << endl;
            if (display_type_ != "detailed") cout << "\t8、用--display detailed可以得到更详细的信息" << endl;
        }
        cout << setfill('=') << setw(sep_width) << "" << setfill(' ') << endl;
    }
    //else cout << (is_all_match_ ? "文件相同." : "文件不同.") << endl;
    else {
        if (is_all_match_) {
            return 1;
        }
        else {
            return -1;
        }
    }

    if (!is_memory_compare_) {
        f1.close();
        f2.close();
    }
    return 0;
}

void txt_compare::result() {
    if (!result_buf_.str().empty()) cout << result_buf_.str();
}

int txt_compare::get_diff_lines() const { return diff_lines_; }

bool txt_compare::is_all_match() const { return is_all_match_; }

string txt_compare::get_result_detail() const { return result_buf_.str(); }