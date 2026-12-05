#ifndef MULTRIX_API_H
#define MULTRIX_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
  #if defined(MULTRIX_BUILDING_LIBRARY)
    #define MULTRIX_API __declspec(dllexport)
  #else
    #define MULTRIX_API __declspec(dllimport)
  #endif
#else
  #define MULTRIX_API __attribute__((visibility("default")))
#endif

#define MULTRIX_ABI_VERSION_MAJOR 1u
#define MULTRIX_ABI_VERSION_MINOR 0u

typedef int32_t multrix_status;
enum {
  MULTRIX_OK = 0,
  MULTRIX_ERROR_INVALID_ARGUMENT = -1,
  MULTRIX_ERROR_UNSUPPORTED = -2,
  MULTRIX_ERROR_IO = -3,
  MULTRIX_ERROR_OUT_OF_MEMORY = -4,
  MULTRIX_ERROR_CANCELLED = -5,
  MULTRIX_ERROR_CODEC = -6,
  MULTRIX_ERROR_ARCHIVE = -7,
  MULTRIX_ERROR_INTERNAL = -127
};

typedef struct multrix_version { uint32_t major, minor, patch; } multrix_version;
typedef struct multrix_rational { int32_t numerator, denominator; } multrix_rational;

typedef enum multrix_channel_layout {
  MULTRIX_CHANNEL_MONO = 1,
  MULTRIX_CHANNEL_STEREO = 2,
  MULTRIX_CHANNEL_2_1 = 3,
  MULTRIX_CHANNEL_4_0 = 4,
  MULTRIX_CHANNEL_5_1 = 6,
  MULTRIX_CHANNEL_7_1 = 8
} multrix_channel_layout;

typedef struct multrix_audio_options {
  uint32_t struct_size;
  uint32_t codec_id;
  uint32_t bitrate_bits_per_second;
  uint32_t sample_rate_hz;
  multrix_channel_layout channels;
  float playback_speed;
  float gain;
  uint32_t flags;
} multrix_audio_options;

typedef enum multrix_blend_mode {
  MULTRIX_BLEND_NORMAL = 0,
  MULTRIX_BLEND_MULTIPLY = 1,
  MULTRIX_BLEND_SCREEN = 2,
  MULTRIX_BLEND_OVERLAY = 3
} multrix_blend_mode;

typedef struct multrix_layer {
  uint32_t struct_size;
  uint64_t layer_id;
  float opacity;
  multrix_blend_mode blend_mode;
  uint32_t visible;
} multrix_layer;

typedef enum multrix_archive_format {
  MULTRIX_ARCHIVE_AUTO = 0,
  MULTRIX_ARCHIVE_TAR,
  MULTRIX_ARCHIVE_TAR_GZ,
  MULTRIX_ARCHIVE_GZ,
  MULTRIX_ARCHIVE_ZIP,
  MULTRIX_ARCHIVE_7Z,
  MULTRIX_ARCHIVE_RAR,
  MULTRIX_ARCHIVE_XZ
} multrix_archive_format;

typedef struct multrix_archive_limits {
  uint32_t struct_size;
  uint64_t max_total_uncompressed_bytes;
  uint64_t max_entry_count;
  uint64_t max_single_entry_bytes;
  uint32_t reject_absolute_paths;
  uint32_t reject_parent_traversal;
  uint32_t reject_symlinks;
} multrix_archive_limits;

/*
 * fd is borrowed: caller retains ownership and must keep it open for the call.
 * Native code must not close it. Duplicate it before passing to a backend that
 * assumes ownership. SAF descriptors are used on Android; never convert a
 * content:// URI to a filesystem path. Some container formats require seek.
 * mmap ranges must be bounds checked and aligned to the runtime page size.
 */
MULTRIX_API multrix_version multrix_get_version(void);
MULTRIX_API uint32_t multrix_get_abi_version(void);
MULTRIX_API const char* multrix_status_message(multrix_status status);

MULTRIX_API multrix_status multrix_media_probe(
  int input_fd, char* output_json_utf8, size_t output_capacity, size_t* output_required);
MULTRIX_API multrix_status multrix_media_convert(
  int input_fd, int output_fd, const multrix_audio_options* options,
  int64_t trim_start_us, int64_t trim_end_us);
MULTRIX_API multrix_status multrix_media_extract_audio(
  int input_video_fd, int output_audio_fd, const multrix_audio_options* options);
MULTRIX_API multrix_status multrix_media_cancel(uint64_t job_id);

typedef uint64_t multrix_document_handle;
MULTRIX_API multrix_status multrix_image_document_create(
  uint32_t width, uint32_t height, multrix_document_handle* output_document);
MULTRIX_API multrix_status multrix_image_document_destroy(multrix_document_handle document);
MULTRIX_API multrix_status multrix_image_layer_add(
  multrix_document_handle document, const multrix_layer* layer, uint64_t* output_layer_id);
MULTRIX_API multrix_status multrix_image_layer_set_opacity(
  multrix_document_handle document, uint64_t layer_id, float opacity);
MULTRIX_API multrix_status multrix_image_export(
  multrix_document_handle document, int output_fd, uint32_t format_id, uint32_t quality);

MULTRIX_API multrix_status multrix_archive_extract(
  int archive_fd, int destination_directory_fd, multrix_archive_format format,
  const multrix_archive_limits* limits);
/* RAR archive creation is deliberately not advertised as supported. */
MULTRIX_API multrix_status multrix_archive_create(
  int output_archive_fd, const int* input_fds, size_t input_count,
  multrix_archive_format format);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* MULTRIX_API_H */
