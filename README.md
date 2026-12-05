# Multrix

**Multrix** is an open-source, offline-first multimedia workspace for **Android and Windows**. It unifies audio/video processing, layered image editing, and archive management around a native engine.

> **Version:** 1.2.1. **Status:** early development scaffold. The C ABI and build layout are established, but codec conversion, image editing, archive operations, GPU acceleration, and AI selection are not implemented yet. This repository is not a production-ready editor/converter.

## Identity
- Repository: [samuel-dev333/Multrix](https://github.com/samuel-dev333/Multrix)
- App: **Multrix**
- Android application ID: `com.samuelDev.Multrix`
- Native library: `libmultrix.so` on Android; `multrix.dll` on Windows
- Platforms: Android and Windows only; no iOS target.

## Permissões e privacidade

### Android
O manifesto declara permissões opcionais para câmera, microfone, localização aproximada e precisa, leitura de contatos, consulta/alteração do estado do Wi-Fi e dispositivos próximos (Wi-Fi/Bluetooth). O armazenamento privado do aplicativo não exige permissão ampla; pastas compartilhadas ou no cartão SD são escolhidas pelo usuário via SAF. Câmera, microfone, localização, contatos, Bluetooth e dispositivos Wi-Fi próximos são permissões sensíveis e o Android solicita consentimento em tempo de execução; o Multrix apresenta um botão para iniciar essa solicitação, em vez de pedir tudo silenciosamente na inicialização. O acesso a Wi-Fi pode continuar sujeito às regras de localização e à versão do Android. Sensores de proximidade e temperatura não têm uma permissão Android dedicada: o aplicativo deve verificar se cada sensor existe no aparelho antes de usá-lo. Declarar permissões não implementa, por si só, captura, gravação, leitura de contatos, varredura de redes ou leitura de sensores.

### Windows (.exe)
O pacote atual é um aplicativo Win32/.NET para Windows, distribuído como executável desktop não empacotado. Nesse modelo, não existe uma lista equivalente de permissões Android que possa ser ativada no executável. Câmera, microfone e localização dependem das APIs usadas pelo aplicativo e dos controles de privacidade do Windows (Configurações > Privacidade e segurança). Bluetooth depende das APIs Bluetooth do Windows e, para dispositivos protegidos, do pareamento/consentimento do usuário. Wi-Fi usa as APIs de rede do Windows; leitura de contatos e sensores depende de integração explícita com as APIs apropriadas e das restrições do sistema. Proximidade e temperatura exigem sensores compatíveis e suporte de driver. Para declarar capacidades de dispositivo em um pacote MSIX, será necessário criar/configurar o empacotamento MSIX; o projeto atual gera executável self-contained e ainda não tem pacote MSIX. Nenhum desses recursos é considerado implementado apenas por esta documentação.

## Inspirations

Multrix is an independent implementation inspired by workflows and feature concepts. It is not affiliated with or endorsed by the referenced products and does not reuse their proprietary source code.

1. **Audio Converter (MP3 AAC OPUS), Bdroid Team** — Google Play:
   https://play.google.com/store/apps/details?id=com.bdroid.audiomediaconverter

   Reference workflows: offline batch conversion, audio extraction from video, precise trimming, bitrate/sample-rate/channel controls, speed and volume adjustment, and metadata/cover editing. Multrix plans to support formats available in its configured codec backends.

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
core-engine/                 # C17 + C++23 native engine
android-app/                 # Kotlin + Java Android application
desktop-app/Multrix.Desktop/  # C# Windows application
tools/python/                # Python developer automation
tools/javascript/             # JavaScript developer tooling
native/                       # generated native outputs (not source-controlled)
docs/
tests/
CMakeLists.txt
```

## Architecture and engineering constraints

- **Native engine:** C17 and C++23, compiled as a real shared native library: libmultrix.so on Android and multrix.dll on Windows. The public C ABI is the boundary for JNI and P/Invoke. C++ classes, STL types, and exceptions stay behind that ABI.
- **C#:** Windows desktop application and managed orchestration through P/Invoke. NativeAOT may be evaluated for suitable Windows components; C# is not automatically converted into an Android .so.
- **Kotlin and Java:** Android application/UI and Android platform integration. They call the native C ABI through JNI; they are not part of the native engine.
- **Python:** optional developer automation, asset preparation, and offline maintenance scripts. Python is not required by the Android/Windows runtime.
- **JavaScript:** optional tooling and future auxiliary interfaces. JavaScript is not in the native engine or critical media-processing path.
- **CPU/GPU:** C/C++ own performance-critical CPU work and GPU backend integration. Use capability detection and supported operating-system graphics APIs (Android Vulkan/OpenGL ES; Windows Direct3D/Vulkan/OpenGL). No application can bypass the OS, GPU driver, or hardware permissions; CPU fallback is mandatory.
- **Pure native boundary:** C and C++ compile to native machine code. The .so is an ELF shared object; Windows uses PE/COFF DLLs. C# remains a separate application layer unless a specific NativeAOT target is built.
- Android file access uses descriptors obtained through the Storage Access Framework. The native API borrows caller descriptors and never closes them. Backends that take ownership must receive a duplicated descriptor. Some media containers require seekable descriptors.
- OpenGL ES 3.x and desktop OpenGL are capability-detected; ES 3.2 / GL 4.6 are not universal device guarantees. CPU fallback is required.
- ARM NEON and x86 SSE/AVX2 paths must be guarded; AVX2 cannot be assumed on all x86-64 CPUs.
- OpenCL is optional and must never be required for startup.
- FFmpeg, libarchive, and LZMA SDK are integration points only; no prebuilt third-party binaries are bundled in this scaffold. Pin official source releases, checksums, licenses, and platform build settings before enabling them.

## Minimum operating systems and architectures

### Android
- Minimum OS: **Android 7.0 (API 24)**.
- One universal APK is configured to include four ABIs: `armeabi-v7a` (ARM 32-bit), `arm64-v8a` (ARM 64-bit), `x86` (x86 32-bit), and `x86_64` (x86 64-bit).
- The APK can only run on devices whose Android version and CPU ABI are supported; hardware capabilities and available memory still affect individual features.

### Windows
- Current minimum target: **Windows 10 version 1809 (build 17763) or later**.
- CI is configured to publish separate self-contained packages for **x86 (32-bit), x86_64 (64-bit), and ARM64 (64-bit)**. The native DLL is compiled for the same architecture as its desktop executable.
- For Windows tooling, Visual Studio CMake calls the 64-bit target x64 and .NET uses RID win-x64; both correspond to the project's documented x86_64 architecture.
- Windows ARM32 is not included: .NET 10's supported Windows desktop architectures are x86, x64, and ARM64, not ARM32. A 32-bit Windows build is provided as x86.
- Microsoft lists Windows 10 support for .NET 10 as limited to specified Enterprise/LTSC releases. Windows 10 Home/Pro editions outside Microsoft's supported lifecycle are not guaranteed to receive .NET 10 platform support. See the [official .NET Windows installation requirements](https://learn.microsoft.com/en-us/dotnet/core/install/windows).

### Windows compatibility policy
Multrix will follow a rolling minimum-Windows-version policy, moving the minimum supported version forward only after the next major Windows release is officially released and compatibility has been reviewed:

| Windows release event | Multrix minimum Windows version |
|---|---|
| Current policy baseline | Windows 10 |
| Windows 12 is officially released | Windows 11 |
| Windows 13 is officially released | Windows 12 |
| Windows 14 is officially released | Windows 13 |

The same rule continues for later major releases: when Windows N is officially released, Multrix's planned minimum becomes Windows N−1. These are future policy decisions, not claims that Windows 12 or Windows 13 have been released. Each change must be made deliberately in the project configuration, CI, documentation, and compatibility tests; this README policy alone does not change the current build target.

## Android ABIs and 16 KB pages

Android native targets receive 16 KB ELF max/common page-size linker options. NDK r28+ enables 16 KB alignment by default, but every prebuilt native dependency must also be checked. ELF alignment alone is not runtime validation; test on a 16 KB-page Android environment.

## Build toolchain

- CMake 3.25+
- Android SDK and stable Android NDK
- Temurin Java 21 for Android CI
- Visual Studio 2025 C++ build tools for Windows
- .NET 10 SDK (LTS) for desktop

.NET 10 is active LTS through November 14, 2028. The project intentionally targets .NET 10 as requested rather than automatically moving to the newer STS line.

## CI

The workflow is configured to build one Android universal APK (Android 7.0+, four ABIs) and three separate self-contained Windows packages (x86, x86_64, ARM64). The Windows x86_64 artifact uses the toolchain's x64 / win-x64 identifiers. Windows builds are matrix jobs so a failure in one architecture does not cancel the others.

## Security requirements

Treat imported media and archives as untrusted. Bound file size, duration, pixel count, entry count, and decompressed bytes. Reject archive path traversal and unsafe symlink targets. Support cancellation and bounded queues. Avoid logging filenames, metadata, or content by default. Keep core workflows local.

## Current milestone

Release 1.2.1 aligns the public Multrix identity across Android, Windows, CMake, and native source paths; adds a native ABI smoke test to Windows CI; and removes the Android all-files-storage permission flow. The application remains an early scaffold: actual media/image/archive processing is not yet implemented. All actual media/image/archive processing remains future implementation work.
