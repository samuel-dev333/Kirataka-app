#include "multrix_api.h"
#include "multrix_hardware.h"

#include <cassert>

int main() {
  const multrix_version version = multrix_get_version();
  assert(version.major == 1u);
  assert(version.minor == 2u);
  assert(version.patch == 1u);

  assert(multrix_get_abi_version() ==
         ((MULTRIX_ABI_VERSION_MAJOR << 16u) | MULTRIX_ABI_VERSION_MINOR));

  multrix_hardware_info hardware{};
  hardware.struct_size = sizeof(hardware);
  assert(multrix_hardware_query(&hardware) == MULTRIX_OK);
  assert(hardware.abi_version == multrix_get_abi_version());

  assert(multrix_media_probe(-1, nullptr, 0u, nullptr) ==
         MULTRIX_ERROR_UNSUPPORTED);
  return 0;
}
