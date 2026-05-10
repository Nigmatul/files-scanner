#include "Config.hpp"

#include <nlohmann/json.hpp>

#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "FileUtils.hpp"

namespace files_scanner {
namespace {

using json = nlohmann::json;

fs::path GetHomeDirectory() {
  const char* home = std::getenv("HOME");
  if (home == nullptr) {
    throw std::runtime_error("HOME environment variable is not set");
  }
  return fs::path(home);
}

FileTypes MakeDefaultFileTypes() {
  FileTypes file_types;

  file_types.categories = {"audio", "video", "images"};

  file_types.extension_to_category = {
      // Audio.
      {".mp3", "audio"},   {".wav", "audio"},  {".flac", "audio"},
      {".aac", "audio"},   {".ogg", "audio"},  {".m4a", "audio"},
      {".opus", "audio"},

      // Video.
      {".mp4", "video"},   {".mkv", "video"},  {".avi", "video"},
      {".mov", "video"},   {".webm", "video"}, {".mpg", "video"},
      {".mpeg", "video"},

      // Images.
      {".jpg", "images"},  {".jpeg", "images"}, {".png", "images"},
      {".gif", "images"},  {".bmp", "images"},  {".webp", "images"},
      {".svg", "images"},
  };

  return file_types;
}

void ValidateScanPath(const fs::path& scan_path) {
  if (!fs::exists(scan_path)) {
    throw std::runtime_error("Scan path does not exist: " +
                             scan_path.string());
  }

  if (!fs::is_directory(scan_path)) {
    throw std::runtime_error("Scan path is not a directory: " +
                             scan_path.string());
  }
}

void ValidateOutputFile(const fs::path& output_file) {
  const fs::path parent_path = output_file.parent_path();

  if (parent_path.empty()) {
    return;
  }

  if (!fs::exists(parent_path)) {
    throw std::runtime_error("Output file parent directory does not exist: " +
                             parent_path.string());
  }

  if (!fs::is_directory(parent_path)) {
    throw std::runtime_error("Output file parent path is not a directory: " +
                             parent_path.string());
  }
}

json ReadJsonFile(const fs::path& config_path) {
  if (!fs::exists(config_path)) {
    throw std::runtime_error("Config path does not exist: " +
                             config_path.string());
  }

  if (!fs::is_regular_file(config_path)) {
    throw std::runtime_error("Config path is not a regular file: " +
                             config_path.string());
  }

  std::ifstream input(config_path);
  if (!input.is_open()) {
    throw std::runtime_error("Could not open config file: " +
                             config_path.string());
  }

  json data;
  input >> data;

  if (!data.is_object()) {
    throw std::runtime_error("Config root must be a JSON object");
  }

  return data;
}

FileTypes LoadFileTypes(const json& extensions) {
  if (!extensions.is_object()) {
    throw std::runtime_error("extensions must be a JSON object");
  }

  FileTypes file_types;

  for (const auto& [category, extensions_list] : extensions.items()) {
    if (category.empty()) {
      throw std::runtime_error("Extension category name must not be empty");
    }

    if (!extensions_list.is_array()) {
      throw std::runtime_error("Extensions list for category '" + category +
                               "' must be an array");
    }

    file_types.categories.insert(category);

    for (const auto& item : extensions_list) {
      if (!item.is_string()) {
        throw std::runtime_error("Extension in category '" + category +
                                 "' must be a string");
      }

      std::string extension =
          utils::NormalizeExtension(item.get<std::string>());
      if (extension.empty()) {
        continue;
      }

      if (file_types.extension_to_category.find(extension) !=
          file_types.extension_to_category.end()) {
        throw std::runtime_error("Duplicate extension in config: " + extension);
      }

      file_types.extension_to_category[extension] = category;
    }
  }

  if (file_types.categories.empty()) {
    throw std::runtime_error("extensions must contain at least one category");
  }

  if (file_types.extension_to_category.empty()) {
    throw std::runtime_error("extensions must contain at least one extension");
  }

  return file_types;
}

}  // namespace

Config MakeDefaultConfig() {
  Config config;

  config.scan_path = GetHomeDirectory();
  config.output_file = config.scan_path / ".media_files";
  config.interval = std::chrono::seconds(10);
  config.file_types = MakeDefaultFileTypes();

  return config;
}

Config LoadConfig(const fs::path& config_path) {
  const json data = ReadJsonFile(config_path);

  Config config = MakeDefaultConfig();

  if (data.contains("scan_path")) {
    if (!data.at("scan_path").is_string()) {
      throw std::runtime_error("scan_path must be a string");
    }

    config.scan_path = data.at("scan_path").get<std::string>();
    ValidateScanPath(config.scan_path);
  }

  if (data.contains("output_file")) {
    if (!data.at("output_file").is_string()) {
      throw std::runtime_error("output_file must be a string");
    }

    config.output_file = data.at("output_file").get<std::string>();
    ValidateOutputFile(config.output_file);
  }

  if (data.contains("interval_ms")) {
    if (!data.at("interval_ms").is_number_integer()) {
      throw std::runtime_error("interval_ms must be an integer");
    }

    const int interval_ms = data.at("interval_ms").get<int>();
    if (interval_ms <= 0) {
      throw std::runtime_error("interval_ms must be positive");
    }

    config.interval = std::chrono::milliseconds(interval_ms);
  }

  if (data.contains("extensions")) {
    config.file_types = LoadFileTypes(data.at("extensions"));
  }

  return config;
}

}  // namespace files_scanner
