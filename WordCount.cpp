#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

// 统计字符数（包括空格、制表符、换行符）
int countCharacters(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return -1;
    }
    
    int charCount = 0;
    char ch;
    while (file.get(ch)) {
        charCount++;
    }
    
    file.close();
    return charCount;
}

// 统计单词数（由空格或逗号分隔）
int countWords(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return -1;
    }
    
    int wordCount = 0;
    string line;
    
    while (getline(file, line)) {
        bool inWord = false;
        
        for (size_t i = 0; i < line.length(); i++) {
            char c = line[i];
            
            // 检查是否是分隔符（空格或逗号）
            if (c == ' ' || c == ',' || c == '\t') {
                if (inWord) {
                    wordCount++;
                    inWord = false;
                }
            } else {
                inWord = true;
            }
        }
        
        // 行尾如果还在单词中，计数加1
        if (inWord) {
            wordCount++;
        }
    }
    
    file.close();
    return wordCount;
}

int main(int argc, char* argv[]) {
    // 检查参数数量
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " [-c|-w] <input_file_name>" << endl;
        cerr << "  -c: count characters" << endl;
        cerr << "  -w: count words" << endl;
        return 1;
    }
    
    string parameter = argv[1];
    string filename = argv[2];
    
    if (parameter == "-c") {
        int count = countCharacters(filename);
        if (count >= 0) {
            cout << "字符数：" << count << endl;
        } else {
            return 1;
        }
    } else if (parameter == "-w") {
        int count = countWords(filename);
        if (count >= 0) {
            cout << "单词数：" << count << endl;
        } else {
            return 1;
        }
    } else {
        cerr << "Error: Invalid parameter. Use -c for characters or -w for words." << endl;
        return 1;
    }
    
    return 0;
}