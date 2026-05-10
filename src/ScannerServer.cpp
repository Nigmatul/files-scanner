#include "ScannerServer.hpp"

#include <iostream>
#include <stdexcept>
#include <thread>
#include <utility>

namespace files_scanner {

ScannerServer::ScannerServer(fs::path scan_path,
                             std::chrono::milliseconds interval,
                             FilesScanner scanner,
                             std::unique_ptr<ISerializer> serializer,
                             std::unique_ptr<IOutput> output)
    : scan_path_(std::move(scan_path)),
      interval_(interval),
      scanner_(std::move(scanner)),
      serializer_(std::move(serializer)),
      output_(std::move(output)) {
  if (interval_.count() <= 0) {
    throw std::runtime_error("ScannerServer interval must be positive");
  }

  if (!serializer_) {
    throw std::runtime_error("Serializer must not be null");
  }

  if (!output_) {
    throw std::runtime_error("Output must not be null");
  }
}

void ScannerServer::RunOnce() {
  const FilesStorage storage = scanner_.Scan(scan_path_);
  const std::string data = serializer_->Serialize(storage);
  output_->Publish(data);
}

void ScannerServer::Run() {
  while (!stop_requested_.load()) {
    try {
      RunOnce();
      std::cout << "Scan completed successfully" << '\n';
    } catch (const std::exception& error) {
      std::cerr << "Scan error: " << error.what() << '\n';
    }

    std::unique_lock<std::mutex> lock(mutex_);
    cv_.wait_for(lock, interval_, [this] { return stop_requested_.load(); });
  }

  std::cout << "Scanner server stopped" << '\n';
}

void ScannerServer::RequestStop() {
  stop_requested_.store(true);
  cv_.notify_all();
}

}  // namespace files_scanner
