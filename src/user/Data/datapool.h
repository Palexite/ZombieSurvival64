
#include <map>
#include <vector>
#include <string>
#include "stdint.h"
namespace DataPool {
    extern std::map<uint16_t, std::string> animPrefixes;

    extern std::map<uint16_t, std::string> itemBaseClasses;

    extern std::map<uint16_t, std::string> AISystems;

    extern std::map<uint16_t, std::string> animTables;

    extern void SetupDefaults();
}