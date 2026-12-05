# Kirataka

**Kirataka** is an open-source, offline-first multimedia workspace for **Android and Windows**. It unifies audio/video processing, layered image editing, and archive management around a native engine.

> **Status:** initial scaffold. The C ABI and build layout are established, but codec conversion, image editing, archive operations, GPU acceleration, and AI selection are not implemented yet. This repository is not a production-ready editor/converter.

## Identity
- Repository: [samuel-dev333/Kirataka-Studio](https://github.com/samuel-dev333/Kirataka-Studio)
- App: **Kirataka**
- Android application ID: `com.kirataka.studio`
- Native library: `libkirataka.so` on Android; `kirataka.dll` on Windows
- Platforms: Android and Windows only; no iOS target.

## Inspirations

Kirataka is an independent implementation inspired by workflows and feature concepts. It is not affiliated with or endorsed by the referenced products and does not reuse their proprietary source code.

1. **Audio Converter (MP3 AAC OPUS), Bdroid Team** — Google Play:
   https://play.google.com/store/apps/details?id=com.bdroid.audiomediaconverter

   Reference workflows: offline batch conversion, audio extraction from video, precise trimming, bitrate/sample-rate/channel controls, speed and volume adjustment, and metadata/cover editing. Kirataka plans to support formats available in its configured codec backends.

2. **Photopea / layered image editor** — product website:
   https://www.photopea.com/

   The supplied https://google.com URL is not a Photopea listing; the official Photopea website is used as the identifiable reference. Planned concepts include multi-layer documents, Normal/Multiply/Screen/Overlay blend modes, RGB/luma curves, vector text layers, opacity, crop tools, and PNG/JPEG/WebP export.

## Planned modules

### Audio & video studio
Offline batch jobs; audio extraction from supported video containers; trim; bitrate, sample rate, channel layout, speed, and gain controls; metadata editing. Candidate formats include MP3, WAV, AAC, FLAC, OGG, M4A, Opus, WMA, AMR, AC-3, MP4, MKV, AVI, MOV, WebM, and GIF. Actual support depends on the enabled FFmpeg build and codec configuration; extensions do not guarantee codec support.

### Layered image studio
Layer stack, visibility, opacity, blend modes, RGB/luma curves, vector text, crop, and PNG/JPEG/WebP export. Intelligent/AI selection is a future offline capability requiring a separately reviewed model; cloud inference is not part of the design.

### Archive manager
Create/extract TAR, TAR.GZ, TGZ, GZ, ZIP, 7Z, RAR, and XZ where the backend supports each operation. RAR creation is not promised; extraction and creation capabilities differ. Archive extraction must reject traversal and unsafe symlinks and enforce decompression limits.

## Repository layout

```
.github/workflows/build.yml
core-engine/include/kirataka_api.h
core-engine/src/kirataka_api.cpp
core-engine/third_party/
android-app/app/src/main/
desktop-app/Kirataka.Desktop/
docs/
tests/
CMakeLists.txt
```

## Architecture and engineering constraints

- C17 modules and C++23 implementation, with a stable public C ABI for JNI and P/Invoke. C++ classes, STL types, and exceptions stay behind the ABI.
- Android file access uses descriptors obtained through the Storage Access Framework. The native API borrows caller descriptors and never closes them. Backends that take ownership must receive a duplicated descriptor. Some media containers require seekable descriptors.
- OpenGL ES 3.x and desktop OpenGL are capability-detected; ES 3.2 / GL 4.6 are not universal device guarantees. CPU fallback is required.
- ARM NEON and x86 SSE/AVX2 paths must be guarded; AVX2 cannot be assumed on all x86-64 CPUs.
- OpenCL is optional and must never be required for startup.
- FFmpeg, libarchive, and LZMA SDK are integration points only; no prebuilt third-party binaries are bundled in this scaffold. Pin official source releases, checksums, licenses, and platform build settings before enabling them.

## Android ABIs and 16 KB pages

Target ABIs: `arm64-v8a`, `armeabi-v7a`, `x86_64`, and `x86`. Android native targets receive 16 KB ELF max/common page-size linker options. NDK r28+ enables 16 KB alignment by default, but every prebuilt native dependency must also be checked. ELF alignment alone is not runtime validation; test on a 16 KB-page Android environment.

## Build toolchain

- CMake 3.25+
- Android SDK and stable Android NDK
- Temurin Java 21 for Android CI
- Visual Studio 2025 C++ build tools for Windows
- .NET 10 SDK (LTS) for desktop

.NET 10 is active LTS through November 14, 2028. The project intentionally targets .NET 10 as requested rather than automatically moving to the newer STS line.

## CI

The workflow uses `actions/checkout@v7`, `actions/setup-java@v6`, and `actions/upload-artifact@v7`, with `ubuntu-26.04` and `windows-2025` runners. Android builds package all four ABIs into the APK. Windows publishes a self-contained x64 desktop app and places the native DLL beside it.

## Security requirements

Treat imported media and archives as untrusted. Bound file size, duration, pixel count, entry count, and decompressed bytes. Reject archive path traversal and unsafe symlink targets. Support cancellation and bounded queues. Avoid logging filenames, metadata, or content by default. Keep core workflows local.

## Current milestone

This commit establishes the initial folder structure, public C header, linkable native stub, Android/Windows app shells, and CI scaffold. All actual media/image/archive processing remains future implementation work.
