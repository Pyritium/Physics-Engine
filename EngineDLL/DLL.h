#pragma once

#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif
