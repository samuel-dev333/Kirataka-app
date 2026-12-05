set(MULTRIX_SOURCES
  src/kirataka_api.cpp
  src/kirataka_hardware.cpp
)
if(MULTRIX_BUILD_SHARED)
  add_library(multrix SHARED ${MULTRIX_SOURCES})
else()
  add_library(multrix STATIC ${MULTRIX_SOURCES})
endif()

target_include_directories(multrix PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_definitions(multrix PRIVATE MULTRIX_BUILDING_LIBRARY=1)

if(MSVC)
  target_compile_options(multrix PRIVATE /W4 /permissive-)
else()
  target_compile_options(multrix PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(ANDROID)
  target_link_options(multrix PRIVATE
    "-Wl,-z,max-page-size=16384"
    "-Wl,-z,common-page-size=16384")
  find_library(ANDROID_LOG_LIB log)
  find_library(ANDROID_LIB android)
  find_library(GLESV3_LIB GLESv3)
  target_link_libraries(multrix PRIVATE ${ANDROID_LOG_LIB} ${ANDROID_LIB})
  if(GLESV3_LIB)
    target_link_libraries(multrix PRIVATE ${GLESV3_LIB})
    target_compile_definitions(multrix PRIVATE MULTRIX_HAS_OPENGLES=1)
  endif()
elseif(WIN32)
  target_compile_definitions(multrix PRIVATE MULTRIX_PLATFORM_WINDOWS=1)
endif()

if(MULTRIX_ENABLE_FFMPEG)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(AVFORMAT REQUIRED IMPORTED_TARGET libavformat)
  pkg_check_modules(AVCODEC REQUIRED IMPORTED_TARGET libavcodec)
  pkg_check_modules(SWSCALE REQUIRED IMPORTED_TARGET libswscale)
  pkg_check_modules(SWRESAMPLE REQUIRED IMPORTED_TARGET libswresample)
  target_link_libraries(multrix PRIVATE PkgConfig::AVFORMAT PkgConfig::AVCODEC PkgConfig::SWSCALE PkgConfig::SWRESAMPLE)
  target_compile_definitions(multrix PRIVATE MULTRIX_HAS_FFMPEG=1)
endif()

if(MULTRIX_ENABLE_ARCHIVE)
  find_package(LibArchive REQUIRED)
  target_link_libraries(multrix PRIVATE LibArchive::LibArchive)
  target_compile_definitions(multrix PRIVATE MULTRIX_HAS_LIBARCHIVE=1)
endif()

if(MULTRIX_ENABLE_OPENCL)
  find_package(OpenCL QUIET)
  if(OpenCL_FOUND)
    target_link_libraries(multrix PRIVATE OpenCL::OpenCL)
    target_compile_definitions(multrix PRIVATE MULTRIX_HAS_OPENCL=1)
  endif()
endif()

set_target_properties(multrix PROPERTIES
  OUTPUT_NAME multrix
  C_VISIBILITY_PRESET hidden
  CXX_VISIBILITY_PRESET hidden
  VISIBILITY_INLINES_HIDDEN YES)
