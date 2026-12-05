#ifndef KIRATAKA_HARDWARE_H
#define KIRATAKA_HARDWARE_H

#include "kirataka_api.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum kirataka_cpu_architecture {
  KIRATAKA_CPU_ARCH_UNKNOWN = 0,
  KIRATAKA_CPU_ARCH_X86 = 1,
  KIRATAKA_CPU_ARCH_X86_64 = 2,
  KIRATAKA_CPU_ARCH_ARM32 = 3,
  KIRATAKA_CPU_ARCH_ARM64 = 4
} kirataka_cpu_architecture;

typedef uint64_t kirataka_cpu_feature_flags;
enum {
  KIRATAKA_CPU_FEATURE_SSE      = UINT64_C(1) << 0,
  KIRATAKA_CPU_FEATURE_SSE2     = UINT64_C(1) << 1,
  KIRATAKA_CPU_FEATURE_SSE3     = UINT64_C(1) << 2,
  KIRATAKA_CPU_FEATURE_SSSE3    = UINT64_C(1) << 3,
  KIRATAKA_CPU_FEATURE_SSE41    = UINT64_C(1) << 4,
  KIRATAKA_CPU_FEATURE_SSE42    = UINT64_C(1) << 5,
  KIRATAKA_CPU_FEATURE_AVX      = UINT64_C(1) << 6,
  KIRATAKA_CPU_FEATURE_AVX2     = UINT64_C(1) << 7,
  KIRATAKA_CPU_FEATURE_AVX512F  = UINT64_C(1) << 8,
  KIRATAKA_CPU_FEATURE_NEON     = UINT64_C(1) << 9
};

typedef uint64_t kirataka_backend_flags;
enum {
  KIRATAKA_BACKEND_OPENGL_ES_LINKED = UINT64_C(1) << 0,
  KIRATAKA_BACKEND_OPENCL_LINKED    = UINT64_C(1) << 1
};

typedef struct kirataka_hardware_info {
  uint32_t struct_size;
  uint32_t abi_version;
  kirataka_cpu_architecture cpu_architecture;
  uint32_t reserved;
  kirataka_cpu_feature_flags cpu_features;
  kirataka_backend_flags linked_backends;
} kirataka_hardware_info;

/*
 * Reports CPU instruction features usable by this process (including OS
 * register-state support for AVX families). linked_backends reports only
 * optional native libraries linked into this build, not device/driver support.
 * GPU device enumeration requires a graphics context and is not implied here.
 */
KIRATAKA_API kirataka_status kirataka_hardware_query(kirataka_hardware_info* output_info);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* KIRATAKA_HARDWARE_H */
