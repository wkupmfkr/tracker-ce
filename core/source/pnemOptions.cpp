// PNEM CE: options in Config > General (see pnemOptions.h).

#include "pnemOptions.h"

#include "mtStructs.h"

namespace pnem
{

constexpr uint8_t kViewTag = 0xd8;
static_assert(kOptionCount == 3);
uint8_t optionMenuValue[kOptionCount] = {};

bool option(Option which)
{
    return which < kOptionCount && (mtConfig.interface.trkrViewFlags & 0xf8) == kViewTag && (mtConfig.interface.trkrViewFlags & (1u << which)) != 0;
}

void optionsFromConfig()
{
    auto& flags = mtConfig.interface.trkrViewFlags;
    // Trkr38-41 used B4: keep Track wrap, start at four once on migration.
    if ((flags & 0xfc) == 0xb4) flags = (flags & 2) ? kViewTag | 2 : 0;
    else if ((flags & 0xf8) != kViewTag) flags = 0;
    for (uint8_t i = 0; i < kOptionCount; i++)
    {
        optionMenuValue[i] = option(static_cast<Option>(i)) ? 1 : 0;
    }
}

void optionChanged()
{
    uint8_t on = 0;
    for (uint8_t i = 0; i < kOptionCount; i++)
    {
        if (optionMenuValue[i] != 0)
        {
            on |= (uint8_t)(1u << i);
        }
    }
    mtConfig.interface.trkrViewFlags = on ? (kViewTag | on) : 0;
}

} // namespace pnem
