#ifndef YADRO_MEDIA_SCANNER_CONFIG_HPP_
#define YADRO_MEDIA_SCANNER_CONFIG_HPP_

#include <chrono>
#include <filesystem>

#include "FileTypes.hpp"

namespace files_scanner {
namespace fs = std::filesystem;

struct Config {
  fs::path scan_path;
  fs::path output_file;
  std::chrono::milliseconds interval;
  FileTypes file_types;
};

Config LoadConfig(const fs::path& path);
Config MakeDefaultConfig();

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_CONFIG_HPP_
