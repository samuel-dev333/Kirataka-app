set(KIRATAKA_SOURCES
  src/kirataka_api.cpp
  src/kirataka_hardware.cpp
)
if(KIRATAKA_BUILD_SHARED)
  add_library(kirataka SHARED ${KIRATAKA_SOURCES})
else()
  add_library(kirataka STATIC ${KIRATAKA_SOURCES})
endif()

target_include_directories(kirataka PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_definitions(kirataka PRIVATE KIRATAKA_BUILDING_LIBRARY=1)

if(MSVC)
  target_compile_options(kirataka PRIVATE /W4 /permissive-)
else()
  target_compile_options(kirataka PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(ANDROID)
  target_link_options(kirataka PRIVATE
    "-Wl,-z,max-page-size=16384"
    "-Wl,-z,common-page-size=16384")
  find_library(ANDROID_LOG_LIB log)
  find_library(ANDROID_LIB android)
  find_library(GLESV3_LIB GLESv3)
  target_link_libraries(kirataka PRIVATE ${ANDROID_LOG_LIB} ${ANDROID_LIB})
  if(GLESV3_LIB)
    target_link_libraries(kirataka PRIVATE ${GLESV3_LIB})
    target_compile_definitions(kirataka PRIVATE KIRATAKA_HAS_OPENGLES=1)
  endif()
elseif(WIN32)
  target_compile_definitions(kirataka PRIVATE KIRATAKA_PLATFORM_WINDOWS=1)
endif()

if(KIRATAKA_ENABLE_FFMPEG)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(AVFORMAT REQUIRED IMPORTED_TARGET libavformat)
  pkg_check_modules(AVCODEC REQUIRED IMPORTED_TARGET libavcodec)
  pkg_check_modules(SWSCALE REQUIRED IMPORTED_TARGET libswscale)
  pkg_check_modules(SWRESAMPLE REQUIRED IMPORTED_TARGET libswresample)
  target_link_libraries(kirataka PRIVATE PkgConfig::AVFORMAT PkgConfig::AVCODEC PkgConfig::SWSCALE PkgConfig::SWRESAMPLE)
  target_compile_definitions(kirataka PRIVATE KIRATAKA_HAS_FFMPEG=1)
endif()

if(KIRATAKA_ENABLE_ARCHIVE)
  find_package(LibArchive REQUIRED)
  target_link_libraries(kirataka PRIVATE LibArchive::LibArchive)
  target_compile_definitions(kirataka PRIVATE KIRATAKA_HAS_LIBARCHIVE=1)
endif()

if(KIRATAKA_ENABLE_OPENCL)
  find_package(OpenCL QUIET)
  if(OpenCL_FOUND)
    target_link_libraries(kirataka PRIVATE OpenCL::OpenCL)
    target_compile_definitions(kirataka PRIVATE KIRATAKA_HAS_OPENCL=1)
  endif()
endif()

set_target_properties(kirataka PROPERTIES
  OUTPUT_NAME kirataka
  C_VISIBILITY_PRESET hidden
  CXX_VISIBILITY_PRESET hidden
  VISIBILITY_INLINES_HIDDEN YES)
