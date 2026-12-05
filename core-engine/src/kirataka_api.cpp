#include "multrix_api.h"

extern "C" {
multrix_version multrix_get_version(void) { return {1u, 2u, 1u}; }
uint32_t multrix_get_abi_version(void) {
  return (MULTRIX_ABI_VERSION_MAJOR << 16u) | MULTRIX_ABI_VERSION_MINOR;
}
const char* multrix_status_message(multrix_status s) {
  switch (s) {
    case MULTRIX_OK: return "Success";
    case MULTRIX_ERROR_INVALID_ARGUMENT: return "Invalid argument";
    case MULTRIX_ERROR_UNSUPPORTED: return "Not implemented or unsupported backend";
    case MULTRIX_ERROR_IO: return "I/O error";
    case MULTRIX_ERROR_OUT_OF_MEMORY: return "Out of memory";
    case MULTRIX_ERROR_CANCELLED: return "Cancelled";
    case MULTRIX_ERROR_CODEC: return "Codec error";
    case MULTRIX_ERROR_ARCHIVE: return "Archive error";
    default: return "Internal error";
  }
}
multrix_status multrix_media_probe(int, char*, size_t, size_t*) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_media_convert(int, int, const multrix_audio_options*, int64_t, int64_t) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_media_extract_audio(int, int, const multrix_audio_options*) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_media_cancel(uint64_t) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_image_document_create(uint32_t, uint32_t, multrix_document_handle*) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_image_document_destroy(multrix_document_handle) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_image_layer_add(multrix_document_handle, const multrix_layer*, uint64_t*) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_image_layer_set_opacity(multrix_document_handle, uint64_t, float) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_image_export(multrix_document_handle, int, uint32_t, uint32_t) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_archive_extract(int, int, multrix_archive_format, const multrix_archive_limits*) { return MULTRIX_ERROR_UNSUPPORTED; }
multrix_status multrix_archive_create(int, const int*, size_t, multrix_archive_format) { return MULTRIX_ERROR_UNSUPPORTED; }
}
