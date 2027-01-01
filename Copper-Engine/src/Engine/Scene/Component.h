#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    // TODO: Replace this, the only reason why this is required atm is because of std::bitset being statically sized. The
    //       plan is to replace the bitset with a custom bitset that stores a few bytes inline and the rest on the heap
    constexpr uint32 MaxComponentTypes = 64;

    extern uint32 componentCounter;

    template<typename T> inline uint32 GetComponentID() {

        static uint32 componentID = 0;
        CU_ASSERT(componentID >= MaxComponentTypes, "Can't define more than {} component types!", MaxComponentTypes);

        return componentID;

    }

}
