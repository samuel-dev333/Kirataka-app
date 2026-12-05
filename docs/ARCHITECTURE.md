# Architecture notes

The public header is the cross-language contract. Keep C++ classes, STL containers, exceptions, and compiler-specific types behind the C ABI. Validate all pointers, sizes, dimensions, descriptors, and structure versions.

## Milestones
1. ABI stability, descriptor helpers, error handling, and native tests.
2. FFmpeg integration with explicit codec/container capability reporting.
3. Archive backend with traversal protection and resource limits.
4. Image document model, CPU compositor, and export.
5. OpenGL ES / desktop OpenGL compositor backends.
6. JNI and P/Invoke adapters, progress, cancellation, and job queue.
7. Offline selection model after licensing, memory, and device-performance review.

No third-party binaries are bundled. Pin upstream versions and checksums, record licenses, and audit transitive dependencies before enabling FFmpeg, libarchive, or LZMA SDK. RAR extraction and creation capabilities must be documented separately.

The API borrows caller-owned descriptors. Duplicate them for libraries that close input handles. Use opaque integer handles with explicit destruction; never expose long-lived C++ object pointers to managed code.


## Language boundaries

| Language | Scope | Runtime role |
|---|---|---|
| C17 | Native core | CPU primitives, low-level memory and stable C ABI |
| C++23 | Native core | Media, image, archive, scheduling and GPU backends |
| C# | Windows desktop | UI, workflows and P/Invoke client |
| Kotlin | Android | UI and Android lifecycle / platform integration |
| Java | Android | Platform utilities and Java/JNI interoperability |
| Python | Developer tools | Optional offline automation and asset/build helpers |
| JavaScript | Developer tools | Optional tooling and auxiliary interfaces |

Python and JavaScript are not embedded in the native engine and are not required to launch the app. The C/C++ shared library must not depend on a Python or JavaScript runtime.

## Native binaries and architecture naming

- Android: CMake builds libkirataka.so separately for armeabi-v7a, arm64-v8a, x86, and x86_64.
- Windows: CMake builds kirataka.dll for x86, x86_64 (Visual Studio generator name x64), and ARM64. The .NET RID for x86_64 is win-x64.
- C and C++ are compiled to native machine code. C# is the Windows application layer and calls the native DLL through P/Invoke; it does not become an Android .so merely by being included in the project.
- CPU optimizations (NEON, SSE, AVX2) must be selected only after runtime capability checks. GPU work must use documented driver APIs and capability detection; never assume every device supports the same Vulkan, OpenGL ES, or Direct3D feature level.
- CPU fallback remains available whenever a GPU backend or feature is unavailable.


## Hardware Abstraction Layer

The HAL contract and API inventory are documented in [HARDWARE_ABSTRACTION.md](HARDWARE_ABSTRACTION.md). Native CPU feature detection is exposed through `kirataka_hardware_query` in `kirataka_hardware.h`. The query distinguishes usable CPU instruction features from optional libraries linked at build time; it does not claim GPU driver/device support. GPU, media, AI, thermal and vendor telemetry integrations remain staged optional backends until implemented and tested.
