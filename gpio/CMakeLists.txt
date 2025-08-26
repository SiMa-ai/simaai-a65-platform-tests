cmake_minimum_required(VERSION 3.16)

project(GPIO_Test)

# gpio util executable
add_executable( "gpio_test"
  gpio_test.c
)

INSTALL(TARGETS "gpio_test"  DESTINATION "${CMAKE_INSTALL_BINDIR}/simaai_pt")
