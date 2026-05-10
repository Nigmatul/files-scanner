#ifndef YADRO_MEDIA_SCANNER_JSONSERIALIZER_HPP_
#define YADRO_MEDIA_SCANNER_JSONSERIALIZER_HPP_

#include <string>

#include "ISerializer.hpp"

namespace files_scanner {

class JsonSerializer final : public ISerializer {
 public:
  std::string Serialize(const FilesStorage& storage) const override;
};

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_JSONSERIALIZER_HPP_
