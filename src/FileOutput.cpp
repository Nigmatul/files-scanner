#include "FileOutput.hpp"

#include <fstream>
#include <stdexcept>
#include <system_error>
#include <utility>

namespace files_scanner {

FileOutput::FileOutput(fs::path output_file)
    : output_file_(std::move(output_file)) {}

void FileOutput::Publish(const std::string& data) {
  const fs::path temporary_file = output_file_.string() + ".tmp";

  {
    std::ofstream output(temporary_file, std::ios::trunc);
    if (!output.is_open()) {
      throw std::runtime_error("Could not open output file: " +
                               temporary_file.string());
    }
    output << data;
  }

  std::error_code rename_error;
  fs::rename(temporary_file, output_file_, rename_error);
  if (rename_error) {
    std::error_code remove_error;
    fs::remove(temporary_file, remove_error);
    throw std::runtime_error("Could not replace output file: " +
                             rename_error.message());
  }
}

}  // namespace files_scanner
