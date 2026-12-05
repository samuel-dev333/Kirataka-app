#ifndef MULTRIX_HARDWARE_H
#define MULTRIX_HARDWARE_H

#include "multrix_api.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum multrix_cpu_architecture {
  MULTRIX_CPU_ARCH_UNKNOWN = 0,
  MULTRIX_CPU_ARCH_X86 = 1,
  MULTRIX_CPU_ARCH_X86_64 = 2,
  MULTRIX_CPU_ARCH_ARM32 = 3,
  MULTRIX_CPU_ARCH_ARM64 = 4
} multrix_cpu_architecture;

typedef uint64_t multrix_cpu_feature_flags;
enum {
  MULTRIX_CPU_FEATURE_SSE      = UINT64_C(1) << 0,
  MULTRIX_CPU_FEATURE_SSE2     = UINT64_C(1) << 1,
  MULTRIX_CPU_FEATURE_SSE3     = UINT64_C(1) << 2,
  MULTRIX_CPU_FEATURE_SSSE3    = UINT64_C(1) << 3,
  MULTRIX_CPU_FEATURE_SSE41    = UINT64_C(1) << 4,
  MULTRIX_CPU_FEATURE_SSE42    = UINT64_C(1) << 5,
  MULTRIX_CPU_FEATURE_AVX      = UINT64_C(1) << 6,
  MULTRIX_CPU_FEATURE_AVX2     = UINT64_C(1) << 7,
  MULTRIX_CPU_FEATURE_AVX512F  = UINT64_C(1) << 8,
  MULTRIX_CPU_FEATURE_NEON     = UINT64_C(1) << 9
};

typedef uint64_t multrix_backend_flags;
enum {
  MULTRIX_BACKEND_OPENGL_ES_LINKED = UINT64_C(1) << 0,
  MULTRIX_BACKEND_OPENCL_LINKED    = UINT64_C(1) << 1
};

typedef struct multrix_hardware_info {
  uint32_t struct_size;
  uint32_t abi_version;
  multrix_cpu_architecture cpu_architecture;
  uint32_t reserved;
  multrix_cpu_feature_flags cpu_features;
  multrix_backend_flags linked_backends;
} multrix_hardware_info;

/*
 * Reports CPU instruction features usable by this process (including OS
 * register-state support for AVX families). linked_backends reports only
 * optional native libraries linked into this build, not device/driver support.
 * GPU device enumeration requires a graphics context and is not implied here.
 */
MULTRIX_API multrix_status multrix_hardware_query(multrix_hardware_info* output_info);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* MULTRIX_HARDWARE_H */
