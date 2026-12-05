#include "kirataka_api.h"

extern "C" {
kirataka_version kirataka_get_version(void) { return {0u, 1u, 0u}; }
uint32_t kirataka_get_abi_version(void) {
  return (KIRATAKA_ABI_VERSION_MAJOR << 16u) | KIRATAKA_ABI_VERSION_MINOR;
}
const char* kirataka_status_message(kirataka_status s) {
  switch (s) {
    case KIRATAKA_OK: return "Success";
    case KIRATAKA_ERROR_INVALID_ARGUMENT: return "Invalid argument";
    case KIRATAKA_ERROR_UNSUPPORTED: return "Not implemented or unsupported backend";
    case KIRATAKA_ERROR_IO: return "I/O error";
    case KIRATAKA_ERROR_OUT_OF_MEMORY: return "Out of memory";
    case KIRATAKA_ERROR_CANCELLED: return "Cancelled";
    case KIRATAKA_ERROR_CODEC: return "Codec error";
    case KIRATAKA_ERROR_ARCHIVE: return "Archive error";
    default: return "Internal error";
  }
}
kirataka_status kirataka_media_probe(int, char*, size_t, size_t*) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_media_convert(int, int, const kirataka_audio_options*, int64_t, int64_t) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_media_extract_audio(int, int, const kirataka_audio_options*) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_media_cancel(uint64_t) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_image_document_create(uint32_t, uint32_t, kirataka_document_handle*) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_image_document_destroy(kirataka_document_handle) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_image_layer_add(kirataka_document_handle, const kirataka_layer*, uint64_t*) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_image_layer_set_opacity(kirataka_document_handle, uint64_t, float) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_image_export(kirataka_document_handle, int, uint32_t, uint32_t) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_archive_extract(int, int, kirataka_archive_format, const kirataka_archive_limits*) { return KIRATAKA_ERROR_UNSUPPORTED; }
kirataka_status kirataka_archive_create(int, const int*, size_t, kirataka_archive_format) { return KIRATAKA_ERROR_UNSUPPORTED; }
}
