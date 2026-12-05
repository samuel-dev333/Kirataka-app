using System.Runtime.InteropServices;

namespace Kirataka.Desktop;

internal static class NativeMethods {
  [DllImport("kirataka", EntryPoint = "kirataka_get_abi_version", CallingConvention = CallingConvention.Cdecl)]
  internal static extern uint GetAbiVersion();
}
