#pragma once

// A set of useful functions for working with files.

#include "Engine/Core/Core.h"

namespace Copper::Utilities {

    bool ReadFile(const fs::path& path, std::string* out);

}
