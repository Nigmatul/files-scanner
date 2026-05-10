#ifndef YADRO_MEDIA_SCANNER_FILEOUTPUT_HPP_
#define YADRO_MEDIA_SCANNER_FILEOUTPUT_HPP_

#include <filesystem>
#include <string>

#include "IOutput.hpp"

namespace files_scanner {
namespace fs = std::filesystem;

class FileOutput final : public IOutput {
 public:
  explicit FileOutput(fs::path output_file);

  void Publish(const std::string& data) override;

 private:
  fs::path output_file_;
};

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_FILEOUTPUT_HPP_
