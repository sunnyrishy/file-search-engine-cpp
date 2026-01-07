#ifndef TOKENIZER_H
#define TOKENIZER_H

#include<bits/stdc++.h>
using namespace std;

class Tokenizer {
public:
    // Convert text to lowercase tokens
    static vector<string> tokenize(const string& text) {
        vector<string> tokens;
        string word;
        
        for (char c : text) {
            if (isalnum(c)) {
                word += tolower(c);
            } else if (!word.empty()) {
                tokens.push_back(word);
                word.clear();
            }
        }
        
        // Don't forget last word
        if (!word.empty()) {
            tokens.push_back(word);
        }
        
        return tokens;
    }
    
    // Remove common stop words
    static vector<string> remove_stop_words(const vector<string>& tokens) {
        static const unordered_set<string> STOP_WORDS = {
            "the", "a", "an", "and", "or", "but", "in", "on", "at", 
            "to", "for", "of", "with", "is", "was", "are", "be"
        };
        
        vector<string> filtered;
        for (const auto& token : tokens) {
            if (STOP_WORDS.find(token) == STOP_WORDS.end()) {
                filtered.push_back(token);
            }
        }
        return filtered;
    }
};

#endif