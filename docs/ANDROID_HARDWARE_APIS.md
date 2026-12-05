# Android Hardware API Catalog — Kirataka

This document extends the project HAL with Android-specific native and framework APIs. It is a broad engineering inventory, not a claim that every listed API is implemented or available on every phone. The Android framework, NDK level, device hardware, vendor driver, runtime permissions and user consent determine actual availability.

## Status legend

- **Implemented:** present in the current repository and compiled by the project.
- **Partially linked:** a system library may be linked, but no complete feature/backend exists.
- **Planned:** documented target; requires implementation, capability detection and tests.
- **Optional/vendor:** available only on selected hardware, Android releases, drivers or vendor stacks.

## 1. CPU, SIMD, threads, memory and timing

| API | Headers / runtime | Purpose | Status / constraints |
|---|---|---|---|
| ARM NEON | `<arm_neon.h>` | 128-bit Advanced SIMD instructions | CPU feature detection is implemented; optimized Kirataka kernels are planned. AArch64 includes Advanced SIMD; 32-bit ARM must be checked. |
| ARM SVE / SVE2 | Compiler/toolchain SVE intrinsics, where supported | Scalable vector processing | Optional architecture extension, not synonymous with NEON and not guaranteed on Android phones. Build a separate feature-gated path only after toolchain and runtime detection. |
| .NET ARM intrinsics | `System.Runtime.Intrinsics.Arm`: `AdvSimd`, `ArmBase`, `Aes`, `Crc32` | Managed SIMD | Planned only if a .NET Android client is introduced; guard every code path with the relevant `IsSupported`. |
| Thread affinity | `<sched.h>`, `sched_setaffinity`, `CPU_SET` | Request CPU affinity for a process/thread | Planned. Android cpusets, scheduler policy and system thermal/power management can constrain or override practical placement. Do not assume an app can control big.LITTLE clusters freely. |
| Memory mapping | `<sys/mman.h>`, `mmap`, `munmap`, `mprotect` | Map files/shared memory and manage virtual-memory protections | Planned. Validate sizes, offsets, page alignment and descriptor ownership. |
| Page locking | `mlock`, `munlock` | Request pages remain resident | Optional and quota-limited; not a guarantee of physical pinning. Avoid for large allocations. |
| Monotonic clock | `<time.h>`, `clock_gettime(CLOCK_MONOTONIC)` | Stable elapsed-time measurement | Planned; use monotonic time for durations, not wall-clock timestamps. |
| CPU/ABI properties | `<sys/system_properties.h>`, NDK CPU feature helpers | Read permitted system properties and detect ABI/features | Planned. Do not treat model strings as stable hardware identifiers. |
| Performance hints | `<android/performance_hint.h>` | Report workload timing and target durations to Android | Planned. This is a hinting interface, not a command to force CPU/GPU clocks. |
| Thermal status | `<android/thermal.h>` | Observe thermal status and adapt workload | Planned. Respond by reducing work/quality; do not promise boost-clock control. |

**Important:** NEON and SVE are different instruction-set extensions. `arm_neon.h` is not the SVE interface. SVE/SVE2 must be treated as optional and separately detected. Likewise, `sched_setaffinity` requests placement but does not grant unrestricted control over Android's scheduler or heterogeneous CPU policy.

## 2. GPU, graphics, compute and display surfaces

| API | Headers / bindings | Purpose | Status / constraints |
|---|---|---|---|
| Vulkan | `<vulkan/vulkan.h>`, `<vulkan/vulkan_android.h>`; C# Silk.NET.Vulkan | Modern graphics and compute | Planned. Enumerate physical devices and query extensions/features at runtime; API presence does not prove GPU support. |
| OpenGL ES 3.x | `<GLES3/gl32.h>`; C# Android OpenGL / Silk.NET.OpenGLES | Rendering and supported compute shaders | Android GLES library may be linked; renderer/context and runtime capability checks are not implemented. ES 3.2 is not universal. |
| EGL | `<EGL/egl.h>`, `<EGL/eglext.h>` | Create/manage graphics contexts and surfaces | Planned. Query EGL configs and extensions. |
| OpenCL | `<CL/cl.h>`, vendor ICD/driver | General-purpose GPU compute | Optional. Availability depends on vendor driver; never assume `libOpenCL.so` exists. |
| Native window | `<android/native_window.h>`, `<android/native_window_jni.h>` | Connect native renderer to Android surfaces | Planned. Surface lifetime follows Android lifecycle. |
| GPU adapter/device query | Vulkan physical-device properties; GL/EGL renderer/version/extensions | Determine actual GPU and supported features | Planned. Do not infer GPU model from phone marketing name. |
| Frame pacing | NDK Choreographer / Android Frame Pacing libraries | Synchronize rendering to display cadence | Planned. Use frame pacing instead of busy loops. |
| Display information | Android DisplayManager / WindowManager; NDK configuration APIs | Refresh rate, size, density, rotation and display changes | Planned; use framework APIs for modern display modes and lifecycle. |

GPU brands such as Adreno, Mali, PowerVR and Xclipse are examples, not API guarantees. Select a backend from actual runtime capabilities and keep a CPU or simpler-renderer fallback.

## 3. Media, camera, image and audio hardware

| API | Headers / framework | Purpose | Status / constraints |
|---|---|---|---|
| MediaCodec / extractor / muxer | `<media/NdkMediaCodec.h>`, `NdkMediaExtractor.h`, `NdkMediaMuxer.h` | Hardware-assisted encode/decode and container I/O | Planned. Codec availability, profiles, sizes and color formats vary by device. |
| FFmpeg | libavcodec, libavformat, libavutil, libswresample, libswscale | Broad format support and media processing | CMake option exists but is disabled by default; no media pipeline implemented. Build and license each ABI separately. |
| Camera2 NDK | `<camera/NdkCameraManager.h>`, `NdkCameraDevice.h`, `NdkCameraCaptureSession.h` | Native camera discovery and capture | Planned. API level 24+; camera permission, lifecycle, camera characteristics and device support apply. The NDK camera API does not expose legacy HAL1-only cameras. |
| Camera framework | Android Camera2 / CameraX (Kotlin/Java) | Higher-level camera lifecycle and compatibility | Planned framework integration; use when it offers safer lifecycle handling than native camera. |
| AAudio | `<aaudio/AAudio.h>` | Low-latency native audio | Planned. Available from API 26; request low latency but query the actual stream mode and handle fallback. |
| Oboe | C++ library wrapping AAudio with OpenSL ES fallback | Cross-version low-latency audio | Planned C++ dependency. Oboe is not a standard C# API; a managed client would require a deliberate binding/interop layer. |
| OpenSL ES | `<SLES/OpenSLES.h>` | Legacy native audio | Compatibility path only; prefer AAudio/Oboe for new development. |
| Audio effects/routing | Android AudioManager / audio attributes (Kotlin/Java) | Route, focus, device changes and audio policy | Planned framework integration; do not assume exclusive control of audio hardware. |
| Android image decoder | NDK Image Decoder APIs | Decode supported image formats to pixel buffers | Planned. Query supported formats and handle memory limits. |

## 4. Shared memory, buffers and synchronization

| API | Headers | Purpose | Status / constraints |
|---|---|---|---|
| AHardwareBuffer | `<android/hardware_buffer.h>`, `<android/hardware_buffer_jni.h>` | Share graphics/media buffers across hardware/process boundaries | Planned. API level 26+; usage flags and formats must be compatible. Zero-copy is not guaranteed. |
| Sync fences | `<android/sync.h>` | Synchronize producer/consumer access to buffers | Planned. API level 26+; wait/ownership/error paths must be handled. |
| EGLImage interop | EGL Android extensions | Import supported native buffers as graphics resources | Planned; requires extension checks and compatible usage/format. |
| Vulkan external memory/semaphores | Vulkan Android extensions | Share buffers and synchronization with Vulkan | Planned; check exact extension and external-handle support per device. |
| Shared memory | `ASharedMemory` / `<android/sharedmem.h>`, POSIX shared memory where available | Share CPU-visible memory | Planned. Apply bounds, protection and lifetime rules. |
| JNI buffer interop | `<android/hardware_buffer_jni.h>`, JNI direct buffers | Pass buffers across Kotlin/Java and native layers | Planned. Define ownership and release semantics explicitly. |

"Zero-copy" is an optimization goal, not a universal property. Locking a hardware buffer for CPU access can cause waits, cache synchronization or copies on some devices. Measure end-to-end performance.

## 5. NPU and on-device AI

| API | Headers / runtime | Purpose | Status / constraints |
|---|---|---|---|
| NNAPI | `<android/NeuralNetworks.h>`, `libneuralnetworks` | Native neural-network execution | Legacy/transition path. Do not make it the only backend; confirm current Android support and framework direction before implementation. |
| LiteRT / TensorFlow Lite C API | LiteRT C API and delegates | On-device model inference | Planned preferred integration candidate; delegate support depends on model ops, runtime and device. |
| ONNX Runtime | C/C++ API, Android execution providers | Run ONNX models with CPU or supported acceleration | Planned. NNAPI/XNNPACK availability and provider compatibility must be tested for chosen version. |
| XNNPACK | ONNX Runtime / LiteRT delegate integration | Optimized CPU inference | Planned; CPU backend, not proof of NPU acceleration. |
| GPU delegates | LiteRT GPU delegate / supported GPU backend | Accelerated inference | Planned; device/driver/operator constraints apply. |
| llama.cpp | C/C++ inference engine, optional Vulkan/OpenCL/NEON backends | Local language models | Planned. Model size, memory, thermal limits and licenses matter. |
| LLamaSharp | .NET bindings for llama.cpp | Managed .NET integration | Optional future binding; not a native Android system API. |
| Cloud AI | HTTPS REST via C# HttpClient or C/C++ libcurl | Remote inference | Optional online feature only. No API keys in source, APK or desktop binaries. |

## 6. Sensors and device motion

Native API: `<android/sensor.h>`, `ASensorManager`, `ASensorEventQueue`, `ASensor`, `ASensorEvent`. Prefer `ASensorManager_getInstanceForPackage()` where available; the older global getter is deprecated.

Sensor types to enumerate at runtime include:
- Accelerometer, gravity and linear acceleration.
- Gyroscope and uncalibrated gyroscope.
- Magnetic field and uncalibrated magnetic field.
- Rotation vector, game rotation vector and geomagnetic rotation vector.
- Light, proximity, pressure/barometer, relative humidity and ambient temperature.
- Step detector and step counter.
- Significant motion and other dynamic sensors exposed by the device.

Status: Planned. The presence and accuracy of each sensor varies. Use event queues, appropriate sampling intervals and batching; unregister/disable sensors when not needed. Sensor sampling can affect battery use and background access is restricted by Android policy.

## 7. Location, GNSS and ranging

- Framework: Kotlin/Java LocationManager and fused location provider where an approved dependency is used.
- Native GNSS measurement/navigation APIs where exposed by the NDK: `<android/location.h>` and supported NDK GNSS interfaces.
- GNSS raw measurements, satellite status, location fixes and geofencing: framework APIs, subject to device support and location permission.
- Wi-Fi RTT, Bluetooth ranging, UWB ranging: Android connectivity/ranging framework APIs; availability depends on chipset, OS version, permissions and user consent.
- C# access: Android framework bindings or JNI bridge; no generic direct C# hardware API.

Status: Planned. Request foreground location only when the feature is active. Background location requires separate justification and permission. Never assume raw GNSS measurements or UWB are available.

## 8. Connectivity and external peripherals

| Hardware / protocol | Android interface | Status / constraints |
|---|---|---|
| Wi-Fi | WifiManager, ConnectivityManager, Wi-Fi Aware / Wi-Fi Direct APIs | Planned framework integration; scan and nearby-device restrictions vary by Android release. |
| Bluetooth Classic | Bluetooth framework APIs | Planned; runtime permissions depend on target SDK. |
| Bluetooth Low Energy | BluetoothLeScanner, BluetoothGatt | Planned; nearby-device permission and scan throttling apply. |
| BLE Audio | Bluetooth audio framework | Optional; device and profile support required. |
| NFC | Android NFC framework | Planned; NFC hardware and manifest permission required. |
| USB Host / Accessory | UsbManager, UsbDeviceConnection | Planned; user approval is required before communicating with a peripheral. |
| UWB | Ranging / UWB framework APIs | Optional; requires compatible UWB hardware and peer/session permissions. |
| Cellular / telephony | ConnectivityManager and approved telephony APIs | Planned only where relevant; sensitive identifiers and restricted telephony permissions are not required by default. |
| Network sockets | NDK networking/POSIX sockets or Kotlin/Java networking | Planned; Android INTERNET permission and secure transport for network access. |
| Cronet | Chromium networking library | Optional for high-throughput/low-latency networking; not hardware access. |

## 9. Display, input, haptics and device interaction

- Native input: `<android/input.h>` for native activity input events.
- Native event loop: `<android/looper.h>` for file-descriptor and input event processing.
- Native window/surface: `ANativeWindow`, Surface and SurfaceTexture interop.
- Display timing: Choreographer, frame-rate APIs and display framework APIs.
- Haptics: VibratorManager / Vibrator framework APIs; amplitude and effect support varies by device.
- Touch, stylus, mouse, keyboard and game controller: Android input framework; use native input only when running a native activity or when a native surface requires it.
- Rotation/orientation: display configuration APIs; do not confuse screen rotation with physical orientation sensors.

Status: Planned. UI lifecycle and accessibility remain owned by Android framework/UI layer.

## 10. Battery, thermal, performance and system health

- Thermal status: NDK thermal APIs / PowerManager thermal status callbacks.
- Performance hints: NDK Performance Hint Manager sessions, with target work duration and actual duration reporting.
- Battery and charging: BatteryManager / Intent battery broadcasts.
- Power-save state: PowerManager.
- Frame pacing and workload adaptation: Choreographer plus performance hints.
- System health and app diagnostics: supported NDK SystemHealth / tracing APIs where appropriate.

Status: Planned. These APIs allow observing conditions and communicating workload hints; they do not grant unrestricted CPU/GPU frequency or voltage control. Reduce workload under thermal pressure and preserve responsiveness.

## 11. Storage, files, memory and system integration

- App-private files/cache: Android Context APIs (Kotlin/Java); native file descriptors passed through JNI.
- Storage Access Framework: ACTION_OPEN_DOCUMENT / ACTION_CREATE_DOCUMENT and content URIs; retain URI permissions as granted.
- NDK storage APIs: `<android/storage_manager.h>` and supported native storage interfaces.
- Native assets: `<android/asset_manager.h>`.
- Bitmap access: `<android/bitmap.h>` / `libjnigraphics`.
- Shared memory: `ASharedMemory`, hardware buffers and file descriptors where appropriate.
- Native services/Binder NDK: `<android/binder_*.h>` for advanced IPC only; prefer higher-level Android components when possible.
- Logging/tracing: `<android/log.h>`, NDK tracing/perfetto-compatible instrumentation.
- System properties: read only supported public properties; do not depend on private undocumented properties or hidden APIs.

Status: Planned. Scoped storage applies. Never turn a `content://` URI into a guessed filesystem path.

## 12. Biometrics and secure hardware boundaries

- BiometricPrompt / BiometricManager (Kotlin/Java) for user-authenticated biometric flows.
- Android Keystore for app cryptographic keys, including hardware-backed keys where the device supports them.
- StrongBox Keymaster/KeyMint where available, queried through supported Keystore characteristics.
- Play Integrity or platform attestation only when a concrete integrity requirement exists.

Status: Optional framework integration. Kirataka should not collect or store biometric templates, bypass authentication, or assume every device has StrongBox or hardware-backed keys.

## 13. JNI and language interoperability

- JNI: `<jni.h>` for C/C++ ↔ Java/Kotlin calls.
- Kotlin/Java owns Android lifecycle, permission prompts, activity results, service bindings and framework callbacks.
- C/C++ owns portable processing and stable C ABI; keep Java objects and JNI references out of long-lived engine interfaces.
- C# (if a .NET Android client is added) uses Android bindings and/or a thin JNI/native interop layer; the current Kirataka Android application is Kotlin-based.
- Python and JavaScript remain optional tooling unless a separate runtime requirement is explicitly approved.

Status: JNI library loading exists in the Android scaffold; the complete hardware bridge and permission/lifecycle adapters are planned.

## 14. Platform and permission rules

1. Check Android API level, NDK symbol availability, ABI, hardware feature declarations, runtime extensions and driver capabilities independently.
2. Do not request all permissions at install time. Request a permission immediately before the user invokes the related feature and explain why.
3. Camera, microphone, location, nearby devices, USB, NFC and background services have distinct permission/lifecycle rules.
4. Do not use hidden APIs, undocumented sysfs nodes, vendor debug interfaces, root-only controls or private device files.
5. Do not force clocks, disable thermal protection, pin every thread to a performance core, or bypass power management.
6. Keep CPU fallback and lower-feature rendering paths. Log feature availability without collecting stable device identifiers.
7. Test on real devices from different GPU vendors and API levels; emulator success does not establish hardware support.

## 15. Recommended implementation order

1. CPU/ABI capability query and monotonic timing.
2. Sensor enumeration and lifecycle-safe sensor event queue.
3. Vulkan device enumeration and OpenGL ES fallback capability query.
4. AAudio/Oboe audio engine.
5. MediaCodec pipeline and camera2 NDK capture.
6. AHardwareBuffer and sync-fence interop.
7. Thermal/performance adaptation.
8. Location/GNSS and optional connectivity peripherals.
9. LiteRT/ONNX inference backends.
10. Optional vendor-specific integrations after device coverage and licensing review.

## Official Android references

- NDK stable APIs: https://developer.android.com/ndk/guides/stable_apis
- NDK API reference: https://developer.android.com/ndk/reference
- Sensors: https://developer.android.com/ndk/reference/group/sensor
- Camera NDK: https://developer.android.com/ndk/reference/group/camera
- AHardwareBuffer: https://developer.android.com/ndk/reference/group/a-hardware-buffer
- Performance Hint Manager: https://developer.android.com/ndk/reference/group/a-performance-hint
- Audio / AAudio: https://developer.android.com/ndk/reference/group/audio
- Vulkan on Android: https://developer.android.com/games/develop/vulkan/overview
- Android connectivity: https://developer.android.com/develop/connectivity
- USB Host: https://developer.android.com/develop/connectivity/usb/host
- Bluetooth permissions: https://developer.android.com/develop/connectivity/bluetooth/bt-permissions
