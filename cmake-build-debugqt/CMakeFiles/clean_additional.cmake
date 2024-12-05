# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\NationalWar_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\NationalWar_autogen.dir\\ParseCache.txt"
  "NationalWar_autogen"
  )
endif()
