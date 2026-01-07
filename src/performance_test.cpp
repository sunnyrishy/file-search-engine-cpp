#include<bits/stdc++.h>
using namespace std;

#include "tokenizer.h"
#include "inverted_index.h"
#include "file_crawler.h"
#include "searcher.h"

struct BenchmarkResult {
    int num_files;
    int total_tokens;
    int unique_terms;
    long long indexing_time_ms;
    double throughput;
    vector<long long> search_times;
};

BenchmarkResult run_benchmark(const string& data_dir, const vector<string>& test_queries) {
    BenchmarkResult result;
    
    // Get files
    vector<string> files = FileCrawler::get_text_files(data_dir);
    result.num_files = files.size();
    
    // Create index
    InvertedIndex index;
    
    // Start indexing timer
    auto start_time = chrono::high_resolution_clock::now();
    
    result.total_tokens = 0;
    
    // Index all files
    for (const auto& filepath : files) {
        string filename = FileCrawler::get_filename(filepath);
        string content = FileCrawler::read_file(filepath);
        
        if (content.empty()) continue;
        
        vector<string> tokens = Tokenizer::tokenize(content);
        tokens = Tokenizer::remove_stop_words(tokens);
        
        result.total_tokens += tokens.size();
        
        for (size_t pos = 0; pos < tokens.size(); pos++) {
            index.add_term(tokens[pos], filename, pos);
        }
    }
    
    auto end_time = chrono::high_resolution_clock::now();
    result.indexing_time_ms = chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();
    
    result.unique_terms = index.get_vocabulary_size();
    result.throughput = (result.total_tokens * 1000.0) / result.indexing_time_ms;
    
    // Test search performance
    Searcher searcher(index);
    
    for (const auto& query : test_queries) {
        auto search_start = chrono::high_resolution_clock::now();
        searcher.search(query);
        auto search_end = chrono::high_resolution_clock::now();
        
        long long search_time = chrono::duration_cast<chrono::microseconds>(search_end - search_start).count();
        result.search_times.push_back(search_time);
    }
    
    return result;
}

void print_results(const BenchmarkResult& result) {
    cout << "\n========================================" << endl;
    cout << "PERFORMANCE BENCHMARK RESULTS" << endl;
    cout << "========================================" << endl;
    
    cout << "\nINDEXING PERFORMANCE:" << endl;
    cout << "  Documents indexed:  " << result.num_files << endl;
    cout << "  Total tokens:       " << result.total_tokens << endl;
    cout << "  Unique terms:       " << result.unique_terms << endl;
    cout << "  Indexing time:      " << result.indexing_time_ms << " ms" << endl;
    cout << "  Throughput:         " << fixed << setprecision(2) << result.throughput << " tokens/sec" << endl;
    cout << "  Time per document:  " << fixed << setprecision(2) 
         << (double)result.indexing_time_ms / result.num_files << " ms" << endl;
    
    if (!result.search_times.empty()) {
        cout << "\nSEARCH PERFORMANCE:" << endl;
        cout << "  Test queries:       " << result.search_times.size() << endl;
        
        long long total_search_time = 0;
        long long min_search = LLONG_MAX;
        long long max_search = 0;
        
        for (auto time : result.search_times) {
            total_search_time += time;
            min_search = min(min_search, time);
            max_search = max(max_search, time);
        }
        
        double avg_search = (double)total_search_time / result.search_times.size();
        
        cout << "  Average search:     " << fixed << setprecision(2) << avg_search << " μs" << endl;
        cout << "  Min search:         " << min_search << " μs" << endl;
        cout << "  Max search:         " << max_search << " μs" << endl;
    }
    
    cout << "\nMEMORY EFFICIENCY:" << endl;
    cout << "  Avg tokens/doc:     " << result.total_tokens / result.num_files << endl;
    cout << "  Vocabulary ratio:   " << fixed << setprecision(2) 
         << (double)result.unique_terms / result.total_tokens * 100 << "%" << endl;
    
    cout << "\n========================================" << endl;
}

int main() {
    cout << "=== SEARCH ENGINE PERFORMANCE TEST ===" << endl << endl;
    
    // Test queries
    vector<string> test_queries = {
        "machine learning",
        "artificial intelligence",
        "database indexing",
        "programming language",
        "algorithm",
        "software development",
        "neural networks",
        "data structure"
    };
    
    cout << "Test configuration:" << endl;
    cout << "  Data directory: data/" << endl;
    cout << "  Test queries: " << test_queries.size() << endl;
    cout << "\nRunning benchmark..." << endl;
    
    // Run benchmark
    BenchmarkResult result = run_benchmark("data", test_queries);
    
    // Print results
    print_results(result);
    
    // Save results to file
    ofstream report("benchmark_results.txt");
    report << "SEARCH ENGINE PERFORMANCE REPORT" << endl;
    report << "================================" << endl;
    report << "Generated: " << time(0) << endl << endl;
    
    report << "Documents:     " << result.num_files << endl;
    report << "Tokens:        " << result.total_tokens << endl;
    report << "Unique terms:  " << result.unique_terms << endl;
    report << "Index time:    " << result.indexing_time_ms << " ms" << endl;
    report << "Throughput:    " << result.throughput << " tokens/sec" << endl;
    
    report.close();
    
    cout << "\n✓ Report saved to: benchmark_results.txt" << endl;
    
    return 0;
}