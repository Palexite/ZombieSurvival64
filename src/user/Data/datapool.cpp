#include "datapool.h"
#include <string>

namespace DataPool {
    std::map<uint16_t, std::string> animPrefixes{};

    std::map<uint16_t, std::string> animTables;

    std::map<uint16_t, std::string> itemBaseClasses{};

    std::map<uint16_t, std::string> AISystems{};

    void SetupDefaults() {
        itemBaseClasses.emplace(0, "pistol_default");
    }

}

