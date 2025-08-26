cmake_minimum_required(VERSION 3.16)

project(MemoryTests)

# Define the link libraries
set(LINK_LIBRARIES simaaimem)

# Add the ddr_test target
add_executable(ddr_test ddr_test.c)
target_link_libraries(ddr_test PRIVATE ${LINK_LIBRARIES})

# Add the memory_test target
add_executable(memory_test memory_test.c)
target_link_libraries(memory_test PRIVATE ${LINK_LIBRARIES})

INSTALL(TARGETS "ddr_test"  DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai_pt)
INSTALL(TARGETS "memory_test"  DESTINATION "${CMAKE_INSTALL_BINDIR}/simaai_pt")
