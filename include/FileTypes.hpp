#ifndef YADRO_MEDIA_SCANNER_FILETYPES_HPP_
#define YADRO_MEDIA_SCANNER_FILETYPES_HPP_

#include <map>
#include <set>
#include <string>
#include <unordered_map>

namespace files_scanner {

struct FileTypes {
  std::set<std::string> categories;
  std::unordered_map<std::string, std::string> extension_to_category;
};

using FilesStorage = std::map<std::string, std::set<std::string>>;

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_FILETYPES_HPP_
