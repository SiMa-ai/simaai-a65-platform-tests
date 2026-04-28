cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME "simaai-platform-tests")
project("${PROJECT_NAME}"
  VERSION 1.0
  DESCRIPTION "SiMa.Ai's platform tests collections"
  LANGUAGES C CXX)

INSTALL (FILES "platform-tests.py" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)

# DDR Test scripts
INSTALL (FILES "ddr/ecc_test_davinci.sh" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)
INSTALL (FILES "ddr/ecc_test_michelangelo.sh" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)

# EMMC scripts
INSTALL (FILES "emmc_sd/emmc_sd_test.sh" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)

# SDMA scripts
INSTALL (FILES "sdma/dma_test.sh" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)

# ETH scripts
INSTALL (FILES "ethernet/set_sgmii_rxtx_loopback.sh" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)
INSTALL (FILES "ethernet/set_sgmii_txrx_loopback.sh" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)
INSTALL (FILES "ethernet/start_sgmii_pattern.sh" DESTINATION ${CMAKE_INSTALL_BINDIR}/simaai-pt)

add_subdirectory(gpio)
add_subdirectory(power-test)
add_subdirectory(ddr)
add_subdirectory(noc)
add_subdirectory(isp_3a)
