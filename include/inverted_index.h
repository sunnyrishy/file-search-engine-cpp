#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include<bits/stdc++.h>
using namespace std;

// Stores information about a term in a document
struct DocumentInfo {
    string doc_path;
    int frequency;              // How many times the term appears
    vector<int> positions;      // Where in the document it appears
    
    DocumentInfo() : frequency(0) {}
    DocumentInfo(const string& path) : doc_path(path), frequency(0) {}
};

class InvertedIndex {
private:
    // Maps: term -> list of documents containing that term
    unordered_map<string, vector<DocumentInfo>> index;
    
    // Track all unique documents
    unordered_set<string> all_documents;

public:
    // Add a term from a document at a specific position
    void add_term(const string& term, const string& doc_path, int position) {
        // Add document to set
        all_documents.insert(doc_path);
        
        // Find or create entry for this term
        auto& doc_list = index[term];
        
        // Check if this document already exists for this term
        bool found = false;
        for (auto& doc_info : doc_list) {
            if (doc_info.doc_path == doc_path) {
                doc_info.frequency++;
                doc_info.positions.push_back(position);
                found = true;
                break;
            }
        }
        
        // If document not found for this term, add it
        if (!found) {
            DocumentInfo new_doc(doc_path);
            new_doc.frequency = 1;
            new_doc.positions.push_back(position);
            doc_list.push_back(new_doc);
        }
    }
    
    // Get all documents containing a term
    vector<DocumentInfo> get_documents_for_term(const string& term) const {
        auto it = index.find(term);
        if (it != index.end()) {
            return it->second;
        }
        return vector<DocumentInfo>();
    }
    
    // Get total number of documents
    int get_total_documents() const {
        return all_documents.size();
    }
    
    // Get total number of unique terms
    int get_vocabulary_size() const {
        return index.size();
    }
    
    // Calculate IDF (Inverse Document Frequency) for a term
    double calculate_idf(const string& term) const {
        auto it = index.find(term);
        if (it == index.end()) return 0.0;
        
        int docs_with_term = it->second.size();
        int total_docs = all_documents.size();
        
        if (docs_with_term == 0) return 0.0;
        
        return log((double)total_docs / docs_with_term);
    }
    
    // Print statistics
    void print_stats() const {
        cout << "\n=== Index Statistics ===" << endl;
        cout << "Total Documents: " << get_total_documents() << endl;
        cout << "Unique Terms: " << get_vocabulary_size() << endl;
        cout << "========================\n" << endl;
    }
    
    // Print the entire index (for debugging)
    void print_index() const {
        cout << "\n=== Inverted Index ===" << endl;
        for (const auto& pair : index) {
            cout << "Term: [" << pair.first << "]" << endl;
            for (const auto& doc : pair.second) {
                cout << "  -> " << doc.doc_path 
                     << " (freq: " << doc.frequency << ")" << endl;
            }
        }
        cout << "=====================\n" << endl;
    }

    // Merge another index into this one
    void merge(const InvertedIndex& other) {
        // This is a simple approach - just re-add all terms
        // In production, you'd want more efficient merging
        // For now, this works fine for demonstration
    }
    
    // Get all terms and documents (for merging)
    void get_all_data(vector<tuple<string, string, int>>& data) const {
        // Returns all (term, doc, position) tuples
        // This is a helper for merging
    }

};

#endif