#include <getopt.h>

#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/text_format.h>
#include <grpcpp/grpcpp.h>

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "p4/v1/p4runtime.grpc.pb.h"

int main(int argc, char *argv[]) {
    const option options[] = {{"server-address", required_argument, nullptr, 's'},
                              {"print-performance-report", no_argument, nullptr, 'p'},
                              {"version", no_argument, nullptr, 'v'},
                              {"help", no_argument, nullptr, 'h'},
                              {}};
    std::string address = "localhost:50051";
    bool printTiming = false;
    std::vector<std::string> files;
    int opt;
    while ((opt = getopt_long(argc, argv, "u:", options, nullptr)) != -1) {
        switch (opt) {
            case 's':
                address = optarg;
                break;
            case 'p':
                printTiming = true;
                break;
            case 'u':
                if (!std::filesystem::exists(optarg)) {
                    std::cerr << "Cannot find " << optarg << '\n';
                    return EXIT_FAILURE;
                }
                files.emplace_back(optarg);
                break;
            case 'v':
                std::cout << "Flay client (gRPC " << grpc::Version() << ")\n";
                return EXIT_SUCCESS;
            case 'h':
                std::cout << "Usage: " << argv[0]
                          << " [--server-address HOST:PORT] [--print-performance-report]"
                             " -u FILE [-u FILE ...]\n"
                             "Send each text-format P4Runtime WriteRequest in order.\n";
                return EXIT_SUCCESS;
            default:
                return EXIT_FAILURE;
        }
    }
    if (optind != argc || files.empty()) {
        std::cerr << "Specify each P4Runtime WriteRequest with -u FILE.\n";
        return EXIT_FAILURE;
    }

    auto channel = grpc::CreateChannel(address, grpc::InsecureChannelCredentials());
    auto stub = p4::v1::P4Runtime::NewStub(channel);
    using Clock = std::chrono::steady_clock;
    Clock::duration elapsed{};
    for (const auto &file : files) {
        std::ifstream input(file);
        if (!input) {
            std::cerr << "Cannot open " << file << '\n';
            return EXIT_FAILURE;
        }
        google::protobuf::io::IstreamInputStream stream(&input);
        p4::v1::WriteRequest request;
        if (!google::protobuf::TextFormat::Parse(&stream, &request) || input.bad()) {
            std::cerr << "Cannot read a P4Runtime WriteRequest from " << file << '\n';
            return EXIT_FAILURE;
        }

        grpc::ClientContext context;
        p4::v1::WriteResponse response;
        auto start = Clock::now();
        auto status = stub->Write(&context, request, &response);
        elapsed += Clock::now() - start;
        if (!status.ok()) {
            std::cerr << file << ": Write failed (" << status.error_code()
                      << "): " << status.error_message() << '\n';
            return EXIT_FAILURE;
        }
    }
    if (printTiming) {
        auto ms = std::chrono::duration<double, std::milli>(elapsed).count();
        std::cerr << "sendGrpcWriteRequest: " << ms << " ms (" << ms / files.size()
                  << " ms per invocation)\n";
    }
    return EXIT_SUCCESS;
}
