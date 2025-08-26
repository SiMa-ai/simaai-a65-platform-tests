cmake_minimum_required(VERSION 3.16)

# set the project name
set(project_name "simaai_noc_util")
project("${project_name}")

# specify the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# noc util executable
add_executable( "noc_util"
  noc.cpp
  JSONHelper.cpp
)

target_include_directories ("noc_util"
    PRIVATE
    include
    include/uapi
)


if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Choose the type of build, options are: None Debug Release RelWithDebInfo MinSizeRel." FORCE)
endif()

install ( DIRECTORY  "include/"  DESTINATION  include/simaai )
INSTALL(TARGETS "noc_util"  DESTINATION "${CMAKE_INSTALL_BINDIR}/simaai_pt")
