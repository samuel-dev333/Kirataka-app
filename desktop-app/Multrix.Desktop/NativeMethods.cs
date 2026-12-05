using System.Runtime.InteropServices;

namespace Multrix.Desktop;

internal static class NativeMethods {
  [DllImport("multrix", EntryPoint = "multrix_get_abi_version", CallingConvention = CallingConvention.Cdecl)]
  internal static extern uint GetAbiVersion();
}
