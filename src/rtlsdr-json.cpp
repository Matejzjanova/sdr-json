#include "parser.h"
#include "rtlsdr_control.h"
#include <chrono>
#include <execution>
#include <iostream>
#include <thread>

ISDRStreamTransfer::Handler handlerFile = [](void *buf, size_t len) -> void {
  const auto now = std::chrono::system_clock::now();
  const std::time_t t_c = std::chrono::system_clock::to_time_t(now);
  std::string name = ctime(&t_c) + std::string("_test.bin");

  std::ofstream out(name, std::ios::binary | std::ios::app);
  out.write(static_cast<const char *>(buf), len);
  out.close();
};

int main(int argc, char **argv) {
  TransferParams transferParams;
  Parser parser(transferParams);
  if (argc < 2) {
    std::cout << "Need json file" << std::endl;
  }
  parser.parse(argv[1]);
  RtlsdrControl rtlsdr(0);
  rtlsdr.setParam(parser.par);
  rtlsdr.setHandler(handlerFile);
  rtlsdr.initialize();
  if (parser.add) {
    rtlsdr.start();
    std::this_thread::sleep_for(std::chrono::seconds(parser.add));
    rtlsdr.stop();
    std::cout << "sdr stop" << std::endl;
    rtlsdr.finalize();
    std::cout << "sdr finalize" << std::endl;
  } else {
    rtlsdr.start();
  }
}
