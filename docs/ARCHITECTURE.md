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
