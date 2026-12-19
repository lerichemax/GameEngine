#pragma once
#include <cstdint>

namespace ecs
{
	using Entity = int32_t;

    #define MAX_ENTITIES 500 //TODO: Should be in a data json file that can be loaded without rebuilding ?
}