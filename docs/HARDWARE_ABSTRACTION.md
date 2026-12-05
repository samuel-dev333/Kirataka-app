# Kirataka Hardware Abstraction Layer (HAL)

## Purpose and contract

The HAL separates Kirataka's portable C ABI from operating-system APIs, device drivers, and optional vendor SDKs. The native engine is C17/C++23. Kotlin/Java call it through JNI on Android; the Windows C# client calls it through P/Invoke. Python and JavaScript remain optional development tools and are not runtime prerequisites.

A shared library (.so on Android, .dll on Windows) is native machine code, but it does not bypass operating-system permissions, driver restrictions, sandboxing, or vendor support. "Direct hardware access" means using documented OS/driver interfaces, not unrestricted access to hardware.

## Implemented in this commit

- CPU architecture identification and runtime detection of SSE-family, AVX, AVX2, AVX-512F, and NEON where the platform exposes reliable detection.
- AVX-family flags are reported only when CPU support and required OS-managed register state are both available.
- C ABI query: `kirataka_hardware_query`, declared in `core-engine/include/kirataka_hardware.h`.
- Build-time reporting for optional OpenCL linkage and Android OpenGL ES library linkage.

The query reports CPU instruction features usable by the process. It does not benchmark the CPU, reveal a full processor model, or prove that a GPU device/context supports a particular graphics feature. A graphics API being linked is not equivalent to runtime device/driver support.

## API inventory and integration status

| Domain | Platform/API | Intended use | Status |
|---|---|---|---|
| CPU SIMD | x86 SSE/SSE2/SSE3/SSSE3/SSE4.1/SSE4.2, AVX/AVX2/AVX-512F | Vectorized CPU processing | Runtime feature detection implemented; optimized kernels not yet integrated |
| CPU SIMD | ARM NEON | Vectorized ARM processing | Runtime/baseline detection implemented; optimized kernels not yet integrated. SVE/SVE2 are separate optional extensions and are not implied by NEON |
| CPU intrinsics | C# `System.Runtime.Intrinsics` | Windows managed-side SIMD | Planned; guard every path with `IsSupported` |
| CPU scheduling/memory | Win32, `VirtualAlloc`, affinity, high-resolution timers | Windows memory and scheduling | Planned; use OS APIs with error checks |
| CPU scheduling/memory | POSIX, `mmap`, affinity, `clock_gettime` | Android/Linux memory and scheduling | Planned; respect sandbox and page alignment |
| Thermal/performance | Android ADPF and thermal APIs | Adapt workload to device thermal state | Planned; API-level/device support checks required |
| GPU | Direct3D 12 / DXGI | Windows rendering and adapter enumeration | Planned; no D3D backend in this build |
| GPU | Vulkan | Cross-platform rendering/compute | Planned; no Vulkan backend in this build |
| GPU | OpenGL ES / EGL | Android rendering | Android GLES library may be linked; context creation, device capability query and renderer are not implemented |
| GPU compute | OpenCL | Optional compute backend | Optional CMake discovery/linking; no compute kernels yet |
| GPU compute | CUDA | NVIDIA-only compute | Optional future backend; requires compatible NVIDIA hardware, driver and toolkit |
| Media | FFmpeg libraries | Codec/container processing | CMake option exists; disabled by default and no media pipeline implemented |
| Media | Windows Media Foundation / DXVA | Windows media and hardware decode | Planned |
| Media | Android NDK MediaCodec / HardwareBuffer | Android media and buffers | Planned |
| AI | ONNX Runtime / DirectML | Cross-platform and Windows inference | Planned |
| AI | NNAPI / LiteRT delegates | Android inference acceleration | Planned; choose supported current runtime/delegate at integration time |
| AI | llama.cpp | Local model inference | Planned; model size and device memory constrain availability |
| Monitoring | NVAPI, AMD ADLX, Intel IGCL | Vendor GPU telemetry | Planned optional vendor adapters; never required for core operation |
| Monitoring | PDH / WMI | Windows system telemetry | Planned |
| Cloud services | OpenAI API / other hosted inference | Optional online AI features | Not part of offline core; require network and user-managed credentials |

## Runtime selection rules

1. Start with a portable CPU implementation.
2. Query runtime CPU features before dispatching an optimized kernel. Never compile the entire baseline library for AVX2/AVX-512 or assume NEON on 32-bit ARM.
3. Treat GPU backends as optional. Enumerate adapters and query actual API/driver feature levels only after a valid graphics/compute context is created.
4. If initialization fails, a device is absent, or a feature is unsupported, report a structured status and use the CPU fallback.
5. Vendor SDKs are optional adapters. Do not make NVAPI, ADLX, IGCL, CUDA, or DirectML mandatory dependencies.
6. Do not assume thermal, affinity, or memory APIs are available on every OS version or Android device.

## Security, privacy and reliability

- Request only Android permissions required by a concrete feature. CPU capability detection itself requires no runtime permission.
- Do not collect or upload hardware identifiers or telemetry by default. Explain any diagnostics and obtain user consent before transmission.
- Never embed cloud API keys in the APK, desktop binary, repository, or source code. Use a secure server-side credential boundary for hosted services.
- Validate all native inputs and structure sizes. Avoid passing C++ objects, STL containers, exceptions, or compiler-specific types across the C ABI.
- Keep file descriptors/handles ownership explicit; never treat Android `content://` URIs as filesystem paths.
- Use bounded allocations and workload limits. GPU/CPU feature availability does not guarantee sufficient memory or thermal headroom.

## Build switches

Optional dependencies remain disabled unless explicitly enabled:
- `KIRATAKA_ENABLE_FFMPEG`
- `KIRATAKA_ENABLE_ARCHIVE`
- `KIRATAKA_ENABLE_OPENCL`

A successful build with a backend disabled does not imply that backend is available at runtime. Record dependency versions, licenses, and checksums before enabling third-party SDKs.


## Android-specific hardware catalog

The detailed Android API inventory, including sensors, GNSS, GPU, media, shared buffers, AI, connectivity, display, thermal, storage, secure hardware and JNI boundaries, is maintained in [ANDROID_HARDWARE_APIS.md](ANDROID_HARDWARE_APIS.md). Each entry distinguishes implementation status from API availability and device support.
