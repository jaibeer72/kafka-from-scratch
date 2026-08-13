cmake_minimum_required(VERSION 3.20)
project(MiniKafkaBroker VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add threading support (required for std::thread)
find_package(Threads REQUIRED)

# Broker Executable
add_executable(mini_kafka_broker src/broker.cpp)
target_link_libraries(mini_kafka_broker PRIVATE Threads::Threads)

# Producer Executable
add_executable(mini_kafka_producer src/producer.cpp)
target_link_libraries(mini_kafka_producer PRIVATE Threads::Threads)

# Consumer Executable
add_executable(mini_kafka_consumer src/consumer.cpp)
target_link_libraries(mini_kafka_consumer PRIVATE Threads::Threads)
