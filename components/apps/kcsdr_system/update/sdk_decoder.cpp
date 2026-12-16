// Selected at build time only for firmware using the repository SDK.
// Include the SDK class through the SDK include directory, not the local C header.
#include <tea.h>
#include <stdint.h>

extern "C" int tea_decode(unsigned char *buf, int size)
{
    if (!buf || size <= 0 || reinterpret_cast<uintptr_t>(buf) % alignof(uint32_t))
        return 0;
    Tea sdk;
    sdk.decode(reinterpret_cast<char *>(buf), size);
    return 1;
}
