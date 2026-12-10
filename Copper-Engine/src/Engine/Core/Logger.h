#pragma once

#include <memory>

#include <spdlog/spdlog.h>

#ifdef CU_DEBUG
#define Log(...) ::Copper::Logger::GetLogger()->trace(__VA_ARGS__)
#define LogWarn(...) ::Copper::Logger::GetLogger()->warn(__VA_ARGS__)
#define LogError(...) ::Copper::Logger::GetLogger()->error(__VA_ARGS__)
#else
#define Log(...)
#define LogWarn(...)
#define LogError(...)
#endif

namespace Copper {

    class Logger {

    public:
        Logger() = delete;

        static void Initialize();

        static inline std::shared_ptr<spdlog::logger> GetLogger() { return m_logger; }
        
    private:
        static std::shared_ptr<spdlog::logger> m_logger;

    };

}
