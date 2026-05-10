#ifndef YADRO_MEDIA_SCANNER_ISERIALIZER_HPP_
#define YADRO_MEDIA_SCANNER_ISERIALIZER_HPP_

#include <string>

#include "FileTypes.hpp"

namespace files_scanner {

class ISerializer {
 public:
  virtual ~ISerializer() = default;

  virtual std::string Serialize(const FilesStorage& storage) const = 0;
};

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_ISERIALIZER_HPP_
