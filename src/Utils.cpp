#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;

std::vector<std::string> get_files_in_directory(const std::string &path) {
  std::vector<std::string> files;
  for (const auto &entry : fs::directory_iterator(path)) {
    if (entry.is_regular_file() && entry.path().extension() == ".txt") {
      files.push_back(entry.path().string());
    }
  }
  return files;
}

std::vector<std::string> tokenize(const std::string &str) {
  std::vector<std::string> tokens;
  std::string current_token;
  for (char c : str) {
    if (std::isalpha(c)) {
      current_token += std::tolower(c);
    } else {
      if (!current_token.empty()) {
        tokens.push_back(current_token);
        current_token.clear();
      }
    }
  }
  if (!current_token.empty()) {
    tokens.push_back(current_token);
  }
  return tokens;
}

std::string to_lower(const std::string &str) {
  std::string lower_str = str;
  std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return lower_str;
}
