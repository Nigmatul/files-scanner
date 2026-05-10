#include <csignal>
#include <iostream>
#include <memory>
#include <pthread.h>
#include <stdexcept>
#include <string>
#include <thread>

#include "Config.hpp"
#include "FileOutput.hpp"
#include "FilesScanner.hpp"
#include "JsonSerializer.hpp"
#include "ScannerServer.hpp"

namespace {

void WaitForStopSignal(files_scanner::ScannerServer* server) {
  sigset_t signal_set;
  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGINT);
  sigaddset(&signal_set, SIGTERM);

  int received_signal = 0;
  const int result = sigwait(&signal_set, &received_signal);
  if (result == 0 && server != nullptr) {
    server->RequestStop();
  }
}

files_scanner::Config ReadConfig(int argc, char* argv[]) {
  if (argc > 2) {
    throw std::runtime_error("Usage: media_scanner [config_path]");
  }

  if (argc == 2) {
    return files_scanner::LoadConfig(argv[1]);
  }

  return files_scanner::MakeDefaultConfig();
}

}  // namespace

int main(int argc, char* argv[]) {
  sigset_t signal_set;
  sigemptyset(&signal_set);
  sigaddset(&signal_set, SIGINT);
  sigaddset(&signal_set, SIGTERM);
  pthread_sigmask(SIG_BLOCK, &signal_set, nullptr);

  try {
    files_scanner::Config config = ReadConfig(argc, argv);
    files_scanner::FilesScanner scanner(config.file_types);

    auto serializer = std::make_unique<files_scanner::JsonSerializer>();
    auto output = std::make_unique<files_scanner::FileOutput>(config.output_file);

    files_scanner::ScannerServer server(config.scan_path, config.interval,
                                        std::move(scanner),
                                        std::move(serializer),
                                        std::move(output));

    std::thread signal_thread(WaitForStopSignal, &server);
    server.Run();
    signal_thread.join();
  } catch (const std::exception& error) {
    std::cerr << "Fatal error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
