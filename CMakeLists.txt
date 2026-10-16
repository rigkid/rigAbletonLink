# SPDX-License-Identifier: GPL-2.0-or-later
# Optional leaf: Ableton Link SDK via FetchContent. Nothing in Kit depends on this.
# Do not FetchContent_MakeAvailable(link) - Link's root CMake builds examples / ASIO SDK.

file(READ "${CMAKE_CURRENT_LIST_DIR}/pack.json" PACK_JSON)
string(JSON PACK_NAME GET "${PACK_JSON}" name)

if(NOT TARGET rigComponent)
	if(DEFINED RIGKIT_ROOT AND NOT RIGKIT_ROOT STREQUAL "")
		set(_rigComponent_dir "${RIGKIT_ROOT}/packs/rigComponent")
	else()
		set(_rigComponent_dir "${CMAKE_SOURCE_DIR}/packs/rigComponent")
	endif()
	if(EXISTS "${_rigComponent_dir}/CMakeLists.txt")
		add_subdirectory("${_rigComponent_dir}" "${CMAKE_BINARY_DIR}/packs/rigComponent")
	else()
		message(FATAL_ERROR "rigAbletonLink requires rigComponent under packs/rigComponent")
	endif()
endif()

include(FetchContent)
# Populate only - AbletonLinkConfig.cmake defines Ableton::Link (header + asio-standalone).
cmake_policy(SET CMP0169 OLD)
FetchContent_Declare(
	ableton_link
	GIT_REPOSITORY https://github.com/Ableton/link.git
	GIT_TAG Link-3.1.2
	GIT_SHALLOW TRUE
	GIT_SUBMODULES "modules/asio-standalone"
	GIT_SUBMODULES_RECURSE FALSE
)
FetchContent_GetProperties(ableton_link)
if(NOT ableton_link_POPULATED)
	FetchContent_Populate(ableton_link)
endif()

if(NOT TARGET Ableton::Link)
	include("${ableton_link_SOURCE_DIR}/AbletonLinkConfig.cmake")
endif()

if(NOT TARGET rigMusicComponent)
	if(DEFINED RIGKIT_ROOT AND NOT RIGKIT_ROOT STREQUAL "")
		set(_rigMusicComponent_dir "${RIGKIT_ROOT}/packs/rigMusicComponent")
	else()
		set(_rigMusicComponent_dir "${CMAKE_SOURCE_DIR}/packs/rigMusicComponent")
	endif()
	if(EXISTS "${_rigMusicComponent_dir}/CMakeLists.txt")
		add_subdirectory("${_rigMusicComponent_dir}" "${CMAKE_BINARY_DIR}/packs/rigMusicComponent")
	else()
		message(FATAL_ERROR "rigAbletonLink requires rigMusicComponent under packs/rigMusicComponent")
	endif()
endif()

add_library(${PACK_NAME} STATIC
	src/rigAbletonLink.cpp
	src/rigAbletonLink.h
)
target_link_libraries(${PACK_NAME} PUBLIC rigkit rigComponent rigMusicComponent Ableton::Link)
target_include_directories(${PACK_NAME} PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/src>
)
if(WIN32)
	# Asio / Link need Winsock + IP helper; Ableton::Link is header-only so apps must see these.
	target_link_libraries(${PACK_NAME} PUBLIC ws2_32 iphlpapi winmm)
endif()
# Link / Asio stay out of PUBLIC includes beyond Ableton::Link - pack .cpp only for rebuild cost.

message(STATUS "Configured pack: ${PACK_NAME} (Ableton Link leaf - GPLv2+; nothing depends on it)")
