#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include "TextAnalytics.h"
#include "Utils.h"

void print_usage() {
    std::cout << "Usage: ./bin/text_analytics <corpus_path> <target_word> <num_threads> <mode>\n";
    std::cout << "  mode: seq, file, intra\n";
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        print_usage();
        return 1;
    }

    std::string corpus_path = argv[1];
    std::string target_word = argv[2];
    int num_threads = std::stoi(argv[3]);
    std::string mode = argv[4];

    std::cout << "Corpus: " << corpus_path << "\n";
    std::cout << "Target Word: " << target_word << "\n";
    std::cout << "Threads: " << num_threads << "\n";
    std::cout << "Mode: " << mode << "\n";

    TextAnalytics analytics;
    
    auto start_time = std::chrono::high_resolution_clock::now();

    if (mode == "seq") {
        analytics.count_sequential(corpus_path, target_word);
    } else if (mode == "file") {
        analytics.count_parallel_file(corpus_path, target_word, num_threads);
    } else if (mode == "intra") {
        analytics.count_parallel_intra(corpus_path, target_word, num_threads);
    } else {
        std::cerr << "Invalid mode.\n";
        return 1;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << "Elapsed time: " << elapsed.count() << "s\n";

    return 0;
}
