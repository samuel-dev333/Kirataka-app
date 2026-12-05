#ifndef KIRATAKA_API_H
#define KIRATAKA_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
  #if defined(KIRATAKA_BUILDING_LIBRARY)
    #define KIRATAKA_API __declspec(dllexport)
  #else
    #define KIRATAKA_API __declspec(dllimport)
  #endif
#else
  #define KIRATAKA_API __attribute__((visibility("default")))
#endif

#define KIRATAKA_ABI_VERSION_MAJOR 1u
#define KIRATAKA_ABI_VERSION_MINOR 0u

typedef int32_t kirataka_status;
enum {
  KIRATAKA_OK = 0,
  KIRATAKA_ERROR_INVALID_ARGUMENT = -1,
  KIRATAKA_ERROR_UNSUPPORTED = -2,
  KIRATAKA_ERROR_IO = -3,
  KIRATAKA_ERROR_OUT_OF_MEMORY = -4,
  KIRATAKA_ERROR_CANCELLED = -5,
  KIRATAKA_ERROR_CODEC = -6,
  KIRATAKA_ERROR_ARCHIVE = -7,
  KIRATAKA_ERROR_INTERNAL = -127
};

typedef struct kirataka_version { uint32_t major, minor, patch; } kirataka_version;
typedef struct kirataka_rational { int32_t numerator, denominator; } kirataka_rational;

typedef enum kirataka_channel_layout {
  KIRATAKA_CHANNEL_MONO = 1,
  KIRATAKA_CHANNEL_STEREO = 2,
  KIRATAKA_CHANNEL_2_1 = 3,
  KIRATAKA_CHANNEL_4_0 = 4,
  KIRATAKA_CHANNEL_5_1 = 6,
  KIRATAKA_CHANNEL_7_1 = 8
} kirataka_channel_layout;

typedef struct kirataka_audio_options {
  uint32_t struct_size;
  uint32_t codec_id;
  uint32_t bitrate_bits_per_second;
  uint32_t sample_rate_hz;
  kirataka_channel_layout channels;
  float playback_speed;
  float gain;
  uint32_t flags;
} kirataka_audio_options;

typedef enum kirataka_blend_mode {
  KIRATAKA_BLEND_NORMAL = 0,
  KIRATAKA_BLEND_MULTIPLY = 1,
  KIRATAKA_BLEND_SCREEN = 2,
  KIRATAKA_BLEND_OVERLAY = 3
} kirataka_blend_mode;

typedef struct kirataka_layer {
  uint32_t struct_size;
  uint64_t layer_id;
  float opacity;
  kirataka_blend_mode blend_mode;
  uint32_t visible;
} kirataka_layer;

typedef enum kirataka_archive_format {
  KIRATAKA_ARCHIVE_AUTO = 0,
  KIRATAKA_ARCHIVE_TAR,
  KIRATAKA_ARCHIVE_TAR_GZ,
  KIRATAKA_ARCHIVE_GZ,
  KIRATAKA_ARCHIVE_ZIP,
  KIRATAKA_ARCHIVE_7Z,
  KIRATAKA_ARCHIVE_RAR,
  KIRATAKA_ARCHIVE_XZ
} kirataka_archive_format;

typedef struct kirataka_archive_limits {
  uint32_t struct_size;
  uint64_t max_total_uncompressed_bytes;
  uint64_t max_entry_count;
  uint64_t max_single_entry_bytes;
  uint32_t reject_absolute_paths;
  uint32_t reject_parent_traversal;
  uint32_t reject_symlinks;
} kirataka_archive_limits;

/*
 * fd is borrowed: caller retains ownership and must keep it open for the call.
 * Native code must not close it. Duplicate it before passing to a backend that
 * assumes ownership. SAF descriptors are used on Android; never convert a
 * content:// URI to a filesystem path. Some container formats require seek.
 * mmap ranges must be bounds checked and aligned to the runtime page size.
 */
KIRATAKA_API kirataka_version kirataka_get_version(void);
KIRATAKA_API uint32_t kirataka_get_abi_version(void);
KIRATAKA_API const char* kirataka_status_message(kirataka_status status);

KIRATAKA_API kirataka_status kirataka_media_probe(
  int input_fd, char* output_json_utf8, size_t output_capacity, size_t* output_required);
KIRATAKA_API kirataka_status kirataka_media_convert(
  int input_fd, int output_fd, const kirataka_audio_options* options,
  int64_t trim_start_us, int64_t trim_end_us);
KIRATAKA_API kirataka_status kirataka_media_extract_audio(
  int input_video_fd, int output_audio_fd, const kirataka_audio_options* options);
KIRATAKA_API kirataka_status kirataka_media_cancel(uint64_t job_id);

typedef uint64_t kirataka_document_handle;
KIRATAKA_API kirataka_status kirataka_image_document_create(
  uint32_t width, uint32_t height, kirataka_document_handle* output_document);
KIRATAKA_API kirataka_status kirataka_image_document_destroy(kirataka_document_handle document);
KIRATAKA_API kirataka_status kirataka_image_layer_add(
  kirataka_document_handle document, const kirataka_layer* layer, uint64_t* output_layer_id);
KIRATAKA_API kirataka_status kirataka_image_layer_set_opacity(
  kirataka_document_handle document, uint64_t layer_id, float opacity);
KIRATAKA_API kirataka_status kirataka_image_export(
  kirataka_document_handle document, int output_fd, uint32_t format_id, uint32_t quality);

KIRATAKA_API kirataka_status kirataka_archive_extract(
  int archive_fd, int destination_directory_fd, kirataka_archive_format format,
  const kirataka_archive_limits* limits);
/* RAR archive creation is deliberately not advertised as supported. */
KIRATAKA_API kirataka_status kirataka_archive_create(
  int output_archive_fd, const int* input_fds, size_t input_count,
  kirataka_archive_format format);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* KIRATAKA_API_H */
