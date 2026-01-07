#include<bits/stdc++.h>
using namespace std;

vector<string> ai_words = {
    "artificial", "intelligence", "machine", "learning", "neural", "networks",
    "deep", "learning", "computer", "vision", "natural", "language", "processing"
};

vector<string> programming_words = {
    "python", "java", "javascript", "programming", "code", "software",
    "algorithm", "data", "structure", "debugging", "testing", "compiler"
};

vector<string> database_words = {
    "database", "sql", "nosql", "indexing", "query", "optimization",
    "transactions", "relational", "mongodb", "postgresql", "mysql"
};

string generate_sentence(const vector<string>& words) {
    string sentence;
    int num_words = 8 + rand() % 8;  // 8-15 words
    
    for (int i = 0; i < num_words; i++) {
        sentence += words[rand() % words.size()];
        if (i < num_words - 1) sentence += " ";
    }
    
    sentence[0] = toupper(sentence[0]);
    sentence += ".";
    
    return sentence;
}

void generate_document(const string& filename, const vector<string>& words, int num_sentences) {
    ofstream file(filename);
    
    for (int i = 0; i < num_sentences; i++) {
        file << generate_sentence(words) << endl;
    }
    
    file.close();
}

int main(int argc, char* argv[]) {
    srand(time(0));
    
    int num_files = 1000;
    if (argc > 1) {
        num_files = atoi(argv[1]);
    }
    
    string output_dir = "data\\";
    
    cout << "Generating " << num_files << " test documents..." << endl;
    
    vector<vector<string>*> all_words = {&ai_words, &programming_words, &database_words};
    vector<string> topics = {"ai", "prog", "db"};
    
    for (int i = 0; i < num_files; i++) {
        int topic_idx = rand() % all_words.size();
        
        stringstream filename;
        filename << output_dir << topics[topic_idx] << "_" 
                 << setfill('0') << setw(4) << (i + 1) << ".txt";
        
        int num_sentences = 5 + rand() % 15;  // 5-20 sentences
        
        generate_document(filename.str(), *all_words[topic_idx], num_sentences);
        
        if ((i + 1) % 100 == 0) {
            cout << "Generated " << (i + 1) << " files..." << endl;
        }
    }
    
    cout << "\n✓ Successfully created " << num_files << " documents!" << endl;
    
    return 0;
}