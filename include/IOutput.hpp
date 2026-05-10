#ifndef YADRO_MEDIA_SCANNER_IOUTPUT_HPP_
#define YADRO_MEDIA_SCANNER_IOUTPUT_HPP_

#include <string>

namespace files_scanner {

class IOutput {
 public:
  virtual ~IOutput() = default;

  virtual void Publish(const std::string& data) = 0;
};

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_IOUTPUT_HPP_
