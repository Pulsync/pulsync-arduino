# Pulsync IDF example — high-level Pulsync API (setWiFi / begin / loop / enableAP)
cmake_minimum_required(VERSION 3.16)

set(EXTRA_COMPONENT_DIRS "${CMAKE_CURRENT_LIST_DIR}/components")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(pulsync_idf_basic)
