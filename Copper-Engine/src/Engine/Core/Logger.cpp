#include "Logger.h"

#include <spdlog/sinks/stdout_color_sinks.h>

namespace Copper {

    std::shared_ptr<spdlog::logger> Logger::m_logger = nullptr;

    static std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> colorSink = nullptr;

    void Logger::Initialize() {

        colorSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        colorSink->set_pattern("%^[%T] %n: %v%$");

        std::vector<spdlog::sink_ptr> sinks = { colorSink };
        m_logger = std::make_shared<spdlog::logger>("Core", sinks.begin(), sinks.end());
        m_logger->set_level(spdlog::level::trace);

    }

}
