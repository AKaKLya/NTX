#pragma once
#include <spdlog/spdlog.h>
#include <memory>
#include <comdef.h>


class Logger
{
public:
    static void Initialize();
    static spdlog::logger& GetEngineLogger() { return *s_EngineLogger.get(); }
    static spdlog::logger& GetClientLogger() { return *s_ClientLogger.get(); }

private:
    static std::shared_ptr<spdlog::logger> s_EngineLogger;
    static std::shared_ptr<spdlog::logger> s_ClientLogger;
};


#define NTX_CORE_TRACE(...)     Logger::GetEngineLogger().trace(__VA_ARGS__)
#define NTX_CORE_INFO(...)      Logger::GetEngineLogger().info(__VA_ARGS__)
#define NTX_CORE_WARN(...)      Logger::GetEngineLogger().warn(__VA_ARGS__)
#define NTX_CORE_ERROR(...)     Logger::GetEngineLogger().error(__VA_ARGS__)
#define NTX_CORE_CRITICAL(...)  Logger::GetEngineLogger().critical(__VA_ARGS__)


#define NTX_TRACE(...)          Logger::GetClientLogger().trace(__VA_ARGS__)
#define NTX_INFO(...)           Logger::GetClientLogger().info(__VA_ARGS__)
