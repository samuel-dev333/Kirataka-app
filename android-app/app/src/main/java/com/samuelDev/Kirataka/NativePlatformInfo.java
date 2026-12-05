package com.samuelDev.Kirataka;

import android.os.Build;

/** Small Java-side Android platform helper; native processing stays in C/C++. */
public final class NativePlatformInfo {
    private NativePlatformInfo() {}

    public static String[] supportedAbis() {
        return Build.SUPPORTED_ABIS.clone();
    }

    public static int apiLevel() {
        return Build.VERSION.SDK_INT;
    }
}
