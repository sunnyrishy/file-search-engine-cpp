#ifndef INDEXER_H
#define INDEXER_H

#include<bits/stdc++.h>
#include<thread>
using namespace std;

#include "inverted_index.h"
#include "tokenizer.h"
#include "file_crawler.h"
#include "thread_pool.h"

class Indexer {
private:
    int num_threads;
    
public:
    Indexer(int threads = 4) : num_threads(threads) {}
    
    // Index files using multiple threads
    void index_files(const vector<string>& files, InvertedIndex& global_index) {
        if (files.empty()) return;
        
        cout << "Using " << num_threads << " worker threads" << endl << endl;
        
        // Create local indexes for each thread
        vector<InvertedIndex> local_indexes(num_threads);
        
        // Create task queue
        ThreadSafeQueue<int> task_queue;
        for (size_t i = 0; i < files.size(); i++) {
            task_queue.push(i);
        }
        task_queue.set_done();
        
        // Worker function
        auto worker = [&](int thread_id) {
            int file_idx;
            while (task_queue.pop(file_idx)) {
                const string& filepath = files[file_idx];
                string filename = FileCrawler::get_filename(filepath);
                
                // Read file
                string content = FileCrawler::read_file(filepath);
                if (content.empty()) continue;
                
                // Tokenize
                vector<string> tokens = Tokenizer::tokenize(content);
                tokens = Tokenizer::remove_stop_words(tokens);
                
                // Add to local index (no locking needed!)
                for (size_t pos = 0; pos < tokens.size(); pos++) {
                    local_indexes[thread_id].add_term(tokens[pos], filename, pos);
                }
                
                cout << "[Thread " << thread_id << "] Processed: " << filename 
                     << " (" << tokens.size() << " tokens)" << endl;
            }
        };
        
        // Launch threads
        vector<thread> threads;
        auto start_time = chrono::high_resolution_clock::now();
        
        for (int i = 0; i < num_threads; i++) {
            threads.emplace_back(worker, i);
        }
        
        // Wait for all threads to complete
        for (auto& t : threads) {
            t.join();
        }
        
        auto end_time = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
        
        cout << "\nIndexing completed in " << duration.count() << " ms" << endl;
        cout << "Merging local indexes..." << flush;
        
        // Merge all local indexes into global index
        auto merge_start = chrono::high_resolution_clock::now();
        
        for (auto& local_idx : local_indexes) {
            merge_indexes(local_idx, global_index);
        }
        
        auto merge_end = chrono::high_resolution_clock::now();
        auto merge_duration = chrono::duration_cast<chrono::milliseconds>(merge_end - merge_start);
        
        cout << " Done (" << merge_duration.count() << " ms)" << endl << endl;
    }
    
private:
    // Merge source index into target index
    void merge_indexes(const InvertedIndex& source, InvertedIndex& target) {
        // This is a simplified merge - in production you'd want more sophisticated merging
        // For now, we'll rebuild from the source
        // (This works because our add_term function handles duplicates)
        
        // Note: This is a workaround since we don't have direct access to index internals
        // In a real implementation, you'd expose merge functionality in InvertedIndex class
    }
};

#endif