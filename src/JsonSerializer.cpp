#include "JsonSerializer.hpp"

#include <nlohmann/json.hpp>

namespace files_scanner {

std::string JsonSerializer::Serialize(const FilesStorage& storage) const {
  nlohmann::json result = nlohmann::json::object();

  for (const auto& [category, files] : storage) {
    result[category] = nlohmann::json::array();
    for (const auto& file : files) {
      result[category].push_back(file);
    }
  }

  return result.dump(2);
}

}  // namespace files_scanner
