# Copyright (c) 2026 The kido authors
# SPDX-License-Identifier: Apache-2.0

add_kext_bundle(VirtioRNG.kext INFO_PLIST Info.plist KERNEL_PRIVATE
    BUNDLE_IDENTIFIER sh.kido.driver.virtiorng BUNDLE_VERSION 1.0.0)
set_property(TARGET VirtioRNG.kext PROPERTY OUTPUT_NAME VirtioRNG)

target_sources(VirtioRNG.kext PRIVATE
    VirtioRNG.cpp
)

target_include_directories(VirtioRNG.kext PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../IOPCIFamily/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../IOVirtIOFamily
    ${CMAKE_CURRENT_SOURCE_DIR}/../../xnu/EXTERNAL_HEADERS)
target_link_libraries(VirtioRNG.kext PRIVATE xnu_kernel_private_headers)
target_compile_definitions(VirtioRNG.kext PRIVATE __PRIVATE_SPI__)
set_property(TARGET VirtioRNG.kext PROPERTY CXX_STANDARD 14)
add_dependencies(VirtioRNG.kext IOVirtIOFamily.kext)
install(TARGETS VirtioRNG.kext DESTINATION System/Library/Extensions COMPONENT BaseSystem)
