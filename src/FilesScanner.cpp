#include "FilesScanner.hpp"

#include <stdexcept>
#include <system_error>
#include <utility>

#include "FileUtils.hpp"

namespace files_scanner {

FilesScanner::FilesScanner(FileTypes file_types)
    : file_types_(std::move(file_types)) {}

FilesStorage FilesScanner::Scan(const fs::path& root_path) const {
  if (!fs::exists(root_path)) {
    throw std::runtime_error("Scan path does not exist: " + root_path.string());
  }

  if (!fs::is_directory(root_path)) {
    throw std::runtime_error("Scan path is not a directory: " +
                             root_path.string());
  }

  FilesStorage storage;
  for (const auto& category : file_types_.categories) {
    storage[category] = {};
  }

  const fs::directory_options options =
      fs::directory_options::skip_permission_denied;

  std::error_code iterator_error;
  fs::recursive_directory_iterator iterator(root_path, options, iterator_error);
  const fs::recursive_directory_iterator end;

  if (iterator_error) {
    throw std::runtime_error("Could not open scan path: " +
                             iterator_error.message());
  }

  while (iterator != end) {
    const fs::directory_entry& entry = *iterator;

    std::error_code entry_error;
    if (entry.is_regular_file(entry_error)) {
      std::optional<std::string> category = ClassifyFile(entry.path());
      if (category.has_value()) {
        std::error_code relative_error;
        fs::path relative_path = fs::relative(entry.path(), root_path,
                                             relative_error);
        storage[*category].insert(relative_error ? entry.path().string()
                                                 : relative_path.string());
      }
    }

    iterator.increment(iterator_error);
    if (iterator_error) {
      // Some files can disappear or become inaccessible during scanning.
      // Skip such entries and continue scanning the rest of the tree.
      iterator_error.clear();
    }
  }

  return storage;
}

std::optional<std::string> FilesScanner::ClassifyFile(
    const fs::path& file_path) const {
  const std::string extension =
      utils::NormalizeExtension(file_path.extension().string());

  if (extension.empty()) {
    return std::nullopt;
  }

  const auto it = file_types_.extension_to_category.find(extension);
  if (it == file_types_.extension_to_category.end()) {
    return std::nullopt;
  }

  return it->second;
}

}  // namespace files_scanner
