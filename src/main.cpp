#include<bits/stdc++.h>
using namespace std;

#include "tokenizer.h"
#include "inverted_index.h"
#include "file_crawler.h"
#include "searcher.h"

int main(int argc, char* argv[]) {
    cout << "=== Multithreaded Search Engine ===" << endl;
    cout << "(Running in single-threaded mode)" << endl << endl;
    
    string data_dir = "data";
    
    // Get all text files
    vector<string> files = FileCrawler::get_text_files(data_dir);
    
    if (files.empty()) {
        cout << "No .txt files found in " << data_dir << endl;
        return 1;
    }
    
    cout << "Found " << files.size() << " documents:" << endl;
    for (const auto& file : files) {
        cout << "  - " << FileCrawler::get_filename(file) << endl;
    }
    cout << endl;
    
    // Create inverted index
    InvertedIndex index;
    
    cout << "Indexing documents..." << endl << endl;
    
    auto start_time = chrono::high_resolution_clock::now();
    
    // Index each file
    int total_tokens = 0;
    for (const auto& filepath : files) {
        string filename = FileCrawler::get_filename(filepath);
        
        // Read file
        string content = FileCrawler::read_file(filepath);
        if (content.empty()) continue;
        
        // Tokenize
        vector<string> tokens = Tokenizer::tokenize(content);
        tokens = Tokenizer::remove_stop_words(tokens);
        
        total_tokens += tokens.size();
        
        // Add to index
        for (size_t pos = 0; pos < tokens.size(); pos++) {
            index.add_term(tokens[pos], filename, pos);
        }
        
        cout << "Processed: " << filename << " (" << tokens.size() << " tokens)" << endl;
    }
    
    auto end_time = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
    
    // Print statistics
    cout << "\n=== Indexing Complete ===" << endl;
    cout << "Time taken: " << duration.count() << " ms" << endl;
    cout << "Total tokens: " << total_tokens << endl;
    cout << "Documents: " << index.get_total_documents() << endl;
    cout << "Unique terms: " << index.get_vocabulary_size() << endl;
    cout << "Throughput: " << (total_tokens * 1000.0 / duration.count()) << " tokens/sec" << endl;
    cout << "=========================\n" << endl;
    
    // Create searcher
    Searcher searcher(index);
    
    // Interactive search loop
    cout << "=== Search Interface ===" << endl;
    cout << "Commands:" << endl;
    cout << "  - Type any search query" << endl;
    cout << "  - 'stats' - Show index statistics" << endl;
    cout << "  - 'quit' - Exit program" << endl << endl;
    
    string query;
    while (true) {
        cout << "Search> ";
        getline(cin, query);
        
        if (query == "quit" || query == "exit") {
            break;
        }
        
        if (query == "stats") {
            index.print_stats();
            continue;
        }
        
        if (query.empty()) {
            continue;
        }
        
        // Perform search
        auto search_start = chrono::high_resolution_clock::now();
        vector<SearchResult> results = searcher.search(query);
        auto search_end = chrono::high_resolution_clock::now();
        auto search_time = chrono::duration_cast<chrono::microseconds>(search_end - search_start);
        
        // Display results
        if (results.empty()) {
            cout << "\nNo results found for: \"" << query << "\"" << endl << endl;
        } else {
            cout << "\nQuery: \"" << query << "\"" << endl;
            cout << "Found " << results.size() << " document(s) in " 
                 << search_time.count() << " μs" << endl;
            searcher.print_results(results, 5);
        }
    }
    
    cout << "Goodbye!" << endl;
    
    return 0;
}