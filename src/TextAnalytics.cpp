#include "TextAnalytics.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <omp.h>

void TextAnalytics::count_sequential(const std::string &corpus_path,
                                     const std::string &target_word) {
  std::cout << "Running sequential count...\n";
  std::vector<std::string> files = get_files_in_directory(corpus_path);
  long long total_count = 0;
  std::string target = to_lower(target_word);

  for (const auto &file_path : files) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
      std::cerr << "Failed to open file: " << file_path << "\n";
      continue;
    }

    std::string line;
    long long file_count = 0;
    while (std::getline(file, line)) {
      std::vector<std::string> tokens = tokenize(line);
      for (const auto &token : tokens) {
        if (token == target) {
          file_count++;
        }
      }
    }
    total_count += file_count;
    // std::cout << "File: " << file_path << " Count: " << file_count << "\n";
  }
  std::cout << "Total occurrences of '" << target_word << "': " << total_count
            << "\n";
}

void TextAnalytics::count_parallel_file(const std::string &corpus_path,
                                        const std::string &target_word,
                                        int num_threads) {
  std::cout << "Running file-level parallel count with " << num_threads
            << " threads...\n";
  std::vector<std::string> files = get_files_in_directory(corpus_path);
  long long total_count = 0;
  std::string target = to_lower(target_word);

  omp_set_num_threads(num_threads);

#pragma omp parallel for reduction(+ : total_count) schedule(dynamic)
  for (size_t i = 0; i < files.size(); ++i) {
    std::ifstream file(files[i]);
    if (!file.is_open()) {
      std::cerr << "Failed to open file: " << files[i] << "\n";
      continue;
    }

    std::string line;
    long long file_count = 0;
    while (std::getline(file, line)) {
      std::vector<std::string> tokens = tokenize(line);
      for (const auto &token : tokens) {
        if (token == target) {
          file_count++;
        }
      }
    }
    total_count += file_count;
  }
  std::cout << "Total occurrences of '" << target_word << "': " << total_count
            << "\n";
}

void TextAnalytics::count_parallel_intra(const std::string &corpus_path,
                                         const std::string &target_word,
                                         int num_threads) {
  std::cout << "Running intra-file parallel count with " << num_threads
            << " threads...\n";
  std::vector<std::string> files = get_files_in_directory(corpus_path);
  long long total_count = 0;
  std::string target = to_lower(target_word);

  for (const auto &file_path : files) {
    std::ifstream file(file_path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
      std::cerr << "Failed to open file: " << file_path << "\n";
      continue;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::string content(size, '\0');
    if (!file.read(&content[0], size)) {
      std::cerr << "Failed to read file: " << file_path << "\n";
      continue;
    }

    long long file_count = 0;
    omp_set_num_threads(num_threads);

#pragma omp parallel reduction(+ : file_count)
    {
      int tid = omp_get_thread_num();
      int nthreads = omp_get_num_threads();
      size_t chunk_size = size / nthreads;
      size_t start = tid * chunk_size;
      size_t end = (tid == nthreads - 1) ? size : (tid + 1) * chunk_size;

      // Adjust start to skip word overlapping from previous chunk
      if (start > 0) {
        // Only skip if we are in the middle of a word (i.e., previous char was
        // alpha)
        if (std::isalpha(content[start]) && std::isalpha(content[start - 1])) {
          while (start < size && std::isalpha(content[start])) {
            start++;
          }
        }
      }
      // Process words starting in [start, end)
      size_t i = start;
      while (i < end) {
        // Skip non-alpha
        while (i < end && !std::isalpha(content[i])) {
          i++;
        }

        if (i >= end)
          break; // No more words starting in this chunk

        // Found start of a word
        size_t word_start = i;
        while (i < size && std::isalpha(content[i])) {
          i++;
        }
        size_t word_end = i;

        // Extract and check word
        std::string word;
        for (size_t k = word_start; k < word_end; ++k) {
          word += std::tolower(content[k]);
        }

        if (word == target) {
          file_count++;
        }
      }
    }
    total_count += file_count;
  }
  std::cout << "Total occurrences of '" << target_word << "': " << total_count
            << "\n";
}
