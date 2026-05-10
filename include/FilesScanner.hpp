#ifndef YADRO_MEDIA_SCANNER_FILESSCANNER_HPP_
#define YADRO_MEDIA_SCANNER_FILESSCANNER_HPP_

#include <filesystem>
#include <optional>
#include <string>

#include "FileTypes.hpp"

namespace files_scanner {
namespace fs = std::filesystem;

class FilesScanner {
 public:
  explicit FilesScanner(FileTypes file_types);

  FilesStorage Scan(const fs::path& root_path) const;

 private:
  FileTypes file_types_;

  std::optional<std::string> ClassifyFile(const fs::path& file_path) const;
};

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_FILESSCANNER_HPP_
