#ifndef SEARCHER_H
#define SEARCHER_H

#include<bits/stdc++.h>
using namespace std;

#include "inverted_index.h"
#include "tokenizer.h"

// Search result with score
struct SearchResult {
    string doc_path;
    double score;
    int total_matches;
    map<string, int> term_frequencies;  // Which terms matched and how often
    
    // Default constructor (ADDED THIS)
    SearchResult() : doc_path(""), score(0.0), total_matches(0) {}
    
    // Constructor with path
    SearchResult(const string& path) : doc_path(path), score(0.0), total_matches(0) {}
};

class Searcher {
private:
    InvertedIndex& index;

public:
    Searcher(InvertedIndex& idx) : index(idx) {}
    
    // Search and rank documents by TF-IDF score
    vector<SearchResult> search(const string& query) {
        // Tokenize query
        vector<string> query_terms = Tokenizer::tokenize(query);
        query_terms = Tokenizer::remove_stop_words(query_terms);
        
        if (query_terms.empty()) {
            return vector<SearchResult>();
        }
        
        // Map: document -> accumulated score
        map<string, SearchResult> doc_scores;
        
        // Process each query term
        for (const auto& term : query_terms) {
            vector<DocumentInfo> docs = index.get_documents_for_term(term);
            double idf = index.calculate_idf(term);
            
            for (const auto& doc : docs) {
                // Create or get existing result
                if (doc_scores.find(doc.doc_path) == doc_scores.end()) {
                    doc_scores[doc.doc_path] = SearchResult(doc.doc_path);
                }
                
                // Calculate TF-IDF for this term in this document
                double tf = (double)doc.frequency;
                double tf_idf = tf * idf;
                
                // Add to total score
                doc_scores[doc.doc_path].score += tf_idf;
                doc_scores[doc.doc_path].total_matches += doc.frequency;
                doc_scores[doc.doc_path].term_frequencies[term] = doc.frequency;
            }
        }
        
        // Convert map to vector
        vector<SearchResult> results;
        for (const auto& pair : doc_scores) {
            results.push_back(pair.second);
        }
        
        // Sort by score (highest first)
        sort(results.begin(), results.end(), 
             [](const SearchResult& a, const SearchResult& b) {
                 return a.score > b.score;
             });
        
        return results;
    }
    
    // Print search results nicely
    void print_results(const vector<SearchResult>& results, int max_results = 10) {
        if (results.empty()) {
            cout << "No results found." << endl;
            return;
        }
        
        cout << "\n=== Top " << min((int)results.size(), max_results) << " Results ===" << endl;
        
        for (int i = 0; i < min((int)results.size(), max_results); i++) {
            const auto& result = results[i];
            cout << "\n" << (i + 1) << ". " << result.doc_path << endl;
            cout << "   Score: " << fixed << setprecision(4) << result.score << endl;
            cout << "   Matches: " << result.total_matches << " term occurrences" << endl;
            cout << "   Terms found: ";
            for (const auto& tf : result.term_frequencies) {
                cout << "[" << tf.first << ":" << tf.second << "] ";
            }
            cout << endl;
        }
        cout << endl;
    }
};

#endif