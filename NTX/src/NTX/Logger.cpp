#include "ntxpch.h"
#include "Logger.h"
#include <spdlog/sinks/stdout_color_sinks.h>


std::shared_ptr<spdlog::logger> Logger::s_EngineLogger;
std::shared_ptr<spdlog::logger> Logger::s_ClientLogger;

void Logger::Initialize()
{
    // 设置日志格式
    spdlog::set_pattern("%^[%T] %n: %v%$");
    // 创建控制台日志记录器
    s_EngineLogger = spdlog::stdout_color_mt("NTX");
    s_EngineLogger->set_level(spdlog::level::trace);

    s_ClientLogger = spdlog::stdout_color_mt("Sandbox");
    s_ClientLogger->set_level(spdlog::level::trace);
}
