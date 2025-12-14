#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

std::vector<std::string> get_files_in_directory(const std::string &path);
std::vector<std::string> tokenize(const std::string &str);
std::string to_lower(const std::string &str);

#endif // UTILS_H
