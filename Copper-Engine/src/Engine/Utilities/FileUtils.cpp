#include "Engine/Utilities/FileUtils.h"

#include <fstream>
#include <sstream>

namespace Copper::Utilities {

    bool ReadFile(const fs::path& path, std::string* out) {

        if (!fs::exists(path)) {

            LogError("Can't read a file that does not exist. Path: '{}'", path);
            return false;

        }

        std::ifstream file;
        file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

        try {

            std::stringstream ss;

            file.open(path);
            ss << file.rdbuf();
            file.close();

            *out = ss.str();

        } catch (std::ifstream::failure e) {

            LogError("Failed to open file. Path: '{}', Error: '{}'", path, e.what());
            return false;

        }


        return true;
    }

}
