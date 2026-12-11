#pragma once

#include "Engine/Core/Logger.h"

#ifdef CU_DEBUG
#ifdef CU_LINUX
#define CU_ASSERT(condition, ...) if (!(condition)) { LogError(__VA_ARGS__); abort(); }
#elif CU_WINDOWS
#define CU_ASSERT(condition, ...) if (!(condition)) { LogError(__VA_ARGS__); __debugbreak(); }
#endif
#else
#define CU_ASSERT(condition, ...)
#endif
