add_library(flay-grpc-service STATIC flay_grpc_service.cpp)
target_link_libraries(flay-grpc-service PUBLIC p4runtime::grpc flay-specialization)

# Linking p4ctoolkit would replace the allocator that gRPC uses for its worker threads.
add_executable(flay-grpc-client client_main.cpp)
target_link_libraries(flay-grpc-client PRIVATE p4runtime::grpc)
