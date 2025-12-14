#ifndef TEXT_ANALYTICS_H
#define TEXT_ANALYTICS_H

#include <string>
#include <vector>

class TextAnalytics {
public:
  void count_sequential(const std::string &corpus_path,
                        const std::string &target_word);
  void count_parallel_file(const std::string &corpus_path,
                           const std::string &target_word, int num_threads);
  void count_parallel_intra(const std::string &corpus_path,
                            const std::string &target_word, int num_threads);
};

#endif // TEXT_ANALYTICS_H
