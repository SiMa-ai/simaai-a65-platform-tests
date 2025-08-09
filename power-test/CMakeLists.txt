cmake_minimum_required(VERSION 3.16)

project(Cpuburn)

# Define the flags
set(CFLAGS "-O3 -march=armv8.2-a+fp+simd -mtune=cortex-a65")

# Create the executable
add_executable(cpuburn)

# source file
target_sources(cpuburn PRIVATE cpuburn-a65.S)
set_source_files_properties(cpuburn-a65.S PROPERTIES LANGUAGE C)

# Custom target for "test"
add_custom_target(test
    COMMAND ${CMAKE_BINARY_DIR}/cpuburn
    COMMAND bash ./monitor_pi.sh
    COMMENT "Running the test"
    DEPENDS cpuburn
)

INSTALL(TARGETS "cpuburn"  DESTINATION "${CMAKE_INSTALL_BINDIR}/simaai_pt")
