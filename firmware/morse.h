//this is all about WHAT the touch controls are so ye 
#pragma once
#include <stdint.h>
namespace ring{
    enum class comms:uint8_t{
        none,
        play,
        prev,
        next,
        volu,
        vold,
        unk
    };
}