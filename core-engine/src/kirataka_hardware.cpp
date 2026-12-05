#include "multrix_hardware.h"

#include <cstring>

#if defined(_WIN32) && (defined(_M_X64) || defined(_M_IX86))
  #include <intrin.h>
#elif (defined(__i386__) || defined(__x86_64__)) && (defined(__GNUC__) || defined(__clang__))
  #include <cpuid.h>
#endif

#if defined(__ANDROID__) || defined(__linux__)
  #include <sys/auxv.h>
  #if defined(__aarch64__)
    #include <asm/hwcap.h>
  #elif defined(__arm__)
    #include <asm/hwcap.h>
  #endif
#endif

namespace {
uint64_t detect_x86_features() {
  uint64_t flags = 0;
#if defined(_WIN32) && (defined(_M_X64) || defined(_M_IX86))
  int regs[4] = {};
  __cpuid(regs, 0);
  const int max_leaf = regs[0];
  if (max_leaf < 1) return flags;
  __cpuidex(regs, 1, 0);
  const unsigned ecx = static_cast<unsigned>(regs[2]);
  const unsigned edx = static_cast<unsigned>(regs[3]);
  if (edx & (1u << 25)) flags |= MULTRIX_CPU_FEATURE_SSE;
  if (edx & (1u << 26)) flags |= MULTRIX_CPU_FEATURE_SSE2;
  if (ecx & (1u << 0)) flags |= MULTRIX_CPU_FEATURE_SSE3;
  if (ecx & (1u << 9)) flags |= MULTRIX_CPU_FEATURE_SSSE3;
  if (ecx & (1u << 19)) flags |= MULTRIX_CPU_FEATURE_SSE41;
  if (ecx & (1u << 20)) flags |= MULTRIX_CPU_FEATURE_SSE42;
  const bool osxsave = (ecx & (1u << 27)) != 0;
  const bool avx_cpu = (ecx & (1u << 28)) != 0;
  const uint64_t xcr0 = osxsave ? _xgetbv(0) : 0;
  const bool avx_os = (xcr0 & 0x6u) == 0x6u;
  if (avx_cpu && avx_os) flags |= MULTRIX_CPU_FEATURE_AVX;
  if (max_leaf >= 7) {
    __cpuidex(regs, 7, 0);
    const unsigned ebx = static_cast<unsigned>(regs[1]);
    if ((ebx & (1u << 5)) && avx_os) flags |= MULTRIX_CPU_FEATURE_AVX2;
    const bool avx512_os = (xcr0 & 0xE6u) == 0xE6u;
    if ((ebx & (1u << 16)) && avx512_os) flags |= MULTRIX_CPU_FEATURE_AVX512F;
  }
#elif (defined(__i386__) || defined(__x86_64__)) && (defined(__GNUC__) || defined(__clang__))
  __builtin_cpu_init();
  if (__builtin_cpu_supports("sse")) flags |= MULTRIX_CPU_FEATURE_SSE;
  if (__builtin_cpu_supports("sse2")) flags |= MULTRIX_CPU_FEATURE_SSE2;
  if (__builtin_cpu_supports("sse3")) flags |= MULTRIX_CPU_FEATURE_SSE3;
  if (__builtin_cpu_supports("ssse3")) flags |= MULTRIX_CPU_FEATURE_SSSE3;
  if (__builtin_cpu_supports("sse4.1")) flags |= MULTRIX_CPU_FEATURE_SSE41;
  if (__builtin_cpu_supports("sse4.2")) flags |= MULTRIX_CPU_FEATURE_SSE42;
  if (__builtin_cpu_supports("avx")) flags |= MULTRIX_CPU_FEATURE_AVX;
  if (__builtin_cpu_supports("avx2")) flags |= MULTRIX_CPU_FEATURE_AVX2;
  if (__builtin_cpu_supports("avx512f")) flags |= MULTRIX_CPU_FEATURE_AVX512F;
#endif
  return flags;
}

multrix_cpu_architecture detect_architecture() {
#if defined(_M_X64) || defined(__x86_64__)
  return MULTRIX_CPU_ARCH_X86_64;
#elif defined(_M_IX86) || defined(__i386__)
  return MULTRIX_CPU_ARCH_X86;
#elif defined(_M_ARM64) || defined(__aarch64__)
  return MULTRIX_CPU_ARCH_ARM64;
#elif defined(_M_ARM) || defined(__arm__)
  return MULTRIX_CPU_ARCH_ARM32;
#else
  return MULTRIX_CPU_ARCH_UNKNOWN;
#endif
}

uint64_t detect_arm_features() {
#if defined(_M_ARM64) || defined(__aarch64__)
  return MULTRIX_CPU_FEATURE_NEON; /* Mandatory in AArch64 execution state. */
#elif defined(__ANDROID__) && defined(__arm__) && defined(HWCAP_NEON)
  return (getauxval(AT_HWCAP) & HWCAP_NEON) ? MULTRIX_CPU_FEATURE_NEON : 0;
#elif defined(__linux__) && defined(__arm__) && defined(HWCAP_NEON)
  return (getauxval(AT_HWCAP) & HWCAP_NEON) ? MULTRIX_CPU_FEATURE_NEON : 0;
#elif defined(_M_ARM)
  return MULTRIX_CPU_FEATURE_NEON;
#else
  return 0;
#endif
}
} // namespace

extern "C" multrix_status multrix_hardware_query(multrix_hardware_info* output_info) {
  if (output_info == nullptr || output_info->struct_size < sizeof(multrix_hardware_info)) {
    return MULTRIX_ERROR_INVALID_ARGUMENT;
  }

  multrix_hardware_info info{};
  info.struct_size = sizeof(multrix_hardware_info);
  info.abi_version = multrix_get_abi_version();
  info.cpu_architecture = detect_architecture();
  info.cpu_features = detect_x86_features() | detect_arm_features();

#if defined(MULTRIX_HAS_OPENCL)
  info.linked_backends |= MULTRIX_BACKEND_OPENCL_LINKED;
#endif
#if defined(MULTRIX_HAS_OPENGLES)
  info.linked_backends |= MULTRIX_BACKEND_OPENGL_ES_LINKED;
#endif

  std::memcpy(output_info, &info, sizeof(info));
  return MULTRIX_OK;
}
