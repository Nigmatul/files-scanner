#ifndef YADRO_MEDIA_SCANNER_SCANNERSERVER_HPP_
#define YADRO_MEDIA_SCANNER_SCANNERSERVER_HPP_

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <filesystem>
#include <memory>
#include <mutex>

#include "FilesScanner.hpp"
#include "IOutput.hpp"
#include "ISerializer.hpp"

namespace files_scanner {
namespace fs = std::filesystem;

class ScannerServer {
 public:
  ScannerServer(fs::path scan_path, std::chrono::milliseconds interval,
                FilesScanner scanner, std::unique_ptr<ISerializer> serializer,
                std::unique_ptr<IOutput> output);

  void Run();
  void RunOnce();
  void RequestStop();

 private:
  fs::path scan_path_;
  std::chrono::milliseconds interval_;

  FilesScanner scanner_;
  std::unique_ptr<ISerializer> serializer_;
  std::unique_ptr<IOutput> output_;

  std::atomic_bool stop_requested_{false};
  std::mutex mutex_;
  std::condition_variable cv_;
};

}  // namespace files_scanner

#endif  // YADRO_MEDIA_SCANNER_SCANNERSERVER_HPP_
