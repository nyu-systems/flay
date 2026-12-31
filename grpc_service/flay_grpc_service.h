#ifndef BACKENDS_P4TOOLS_MODULES_FLAY_GRPC_SERVICE_FLAY_GRPC_SERVICE_H_
#define BACKENDS_P4TOOLS_MODULES_FLAY_GRPC_SERVICE_FLAY_GRPC_SERVICE_H_
#include <grpcpp/grpcpp.h>

#include <future>

#include "backends/p4tools/modules/flay/core/specialization/flay_service.h"
#include "p4/v1/p4runtime.grpc.pb.h"

namespace P4::P4Tools::Flay {

class FlayService final : public FlayServiceBase, public p4::v1::P4Runtime::Service {
    /// For exiting the gRPC server (useful for benchmarking).
    std::promise<void> exitRequested;

 public:
    explicit FlayService(const FlayCompilerResult &compilerResult,
                         IncrementalAnalysisMap incrementalAnalysisMap);

    /// Start the Flay gRPC server and listen to incoming requests.
    bool startServer(const std::string &serverAddress);

    /// Process an incoming gRPC request. This is typically a P4Runtime control plane update.
    grpc::Status Write(grpc::ServerContext * /*context*/, const p4::v1::WriteRequest *request,
                       p4::v1::WriteResponse * /*response*/) override;
};

}  // namespace P4::P4Tools::Flay

#endif  // BACKENDS_P4TOOLS_MODULES_FLAY_GRPC_SERVICE_FLAY_GRPC_SERVICE_H_
