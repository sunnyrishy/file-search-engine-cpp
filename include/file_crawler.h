#ifndef FILE_CRAWLER_H
#define FILE_CRAWLER_H

#include<bits/stdc++.h>
#include<windows.h>  
using namespace std;

class FileCrawler {
public:
    // Get all .txt files from a directory (Windows version)
    static vector<string> get_text_files(const string& directory) {
        vector<string> files;
        
        string search_path = directory + "\\*.txt";
        WIN32_FIND_DATAA find_data;
        HANDLE h_find = FindFirstFileA(search_path.c_str(), &find_data);
        
        if (h_find == INVALID_HANDLE_VALUE) {
            cerr << "Error: Cannot open directory " << directory << endl;
            return files;
        }
        
        do {
            if (!(find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                string filepath = directory + "\\" + find_data.cFileName;
                files.push_back(filepath);
            }
        } while (FindNextFileA(h_find, &find_data) != 0);
        
        FindClose(h_find);
        return files;
    }
    
    // Read entire file content
    static string read_file(const string& filepath) {
        ifstream file(filepath);
        if (!file.is_open()) {
            cerr << "Error: Cannot open file " << filepath << endl;
            return "";
        }
        
        stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    
    // Get just filename from full path
    static string get_filename(const string& filepath) {
        size_t pos = filepath.find_last_of("/\\");
        if (pos != string::npos) {
            return filepath.substr(pos + 1);
        }
        return filepath;
    }
};

#endif