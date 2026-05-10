#include "FileUtils.hpp"

#include <algorithm>
#include <cctype>

namespace files_scanner::utils {

std::string NormalizeExtension(std::string extension) {
  std::transform(extension.begin(), extension.end(), extension.begin(),
                 [](unsigned char ch) {
                   return static_cast<char>(std::tolower(ch));
                 });

  if (!extension.empty() && extension.front() != '.') {
    extension = "." + extension;
  }

  return extension;
}

}  // namespace files_scanner::utils
