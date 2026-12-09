#pragma once

#include "Template/Core/Message.h"

#include <chrono>
#include <deque>

#define MAX_MESSAGES 1024

namespace Template
{
    class UIRenderer;
    class LogRenderer;

    class Log
    {
    public:
        static void Init();

        static std::deque<Message> GetMessageHistory() { return m_MessageHistory; }
    public:
        template <typename... Args>
        static void Trace(MessageSource source, const char* message, Args... args) { ProcessMessage(source, MessageType::TRACE, message, args...); }
        template <typename... Args>
        static void Info(MessageSource source, const char* message, Args... args) { ProcessMessage(source, MessageType::INFO, message, args...); }
        template <typename... Args>
        static void Warn(MessageSource source, const char* message, Args... args) { ProcessMessage(source, MessageType::WARN, message, args...); }
        template <typename... Args>
        static void Error(MessageSource source, const char* message, Args... args) { ProcessMessage(source, MessageType::ERROR, message, args...); }
    private:
        template <typename... Args>
        static void ProcessMessage(MessageSource source, MessageType type, const char* message, Args... args)
        {
            Message msg;

            auto secs = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch());
            std::string formatted = FormatMessage(message, args...);
            msg.Message = std::move(formatted);
            msg.Source = source;
            msg.Time = secs.count();
            msg.Type = type;

            m_MessageHistory.push_back(msg);
            if (m_MessageHistory.size() > MAX_MESSAGES)
            {
                m_MessageHistory.pop_front();
            }
        }

        template <typename... Args>
        static std::string FormatMessage(std::string_view message, Args&&... args)
        {
            return std::vformat(message, std::make_format_args(args...));
        }
    private:
        static std::deque<Message> m_MessageHistory;
        static std::shared_ptr<LogRenderer> m_LogRenderer;
    };
}

#define CL_CORE_TRACE(...)  ::Template::Log::Trace(Template::MessageSource::SERVER, __VA_ARGS__)
#define CL_CORE_INFO(...)   ::Template::Log::Info(Template::MessageSource::SERVER, __VA_ARGS__)
#define CL_CORE_WARN(...)   ::Template::Log::Warn(Template::MessageSource::SERVER, __VA_ARGS__)
#define CL_CORE_ERROR(...)  ::Template::Log::Error(Template::MessageSource::SERVER, __VA_ARGS__)

#define CL_TRACE(...)       ::Template::Log::Trace(Template::MessageSource::CLIENT, __VA_ARGS__)
#define CL_INFO(...)        ::Template::Log::Info(Template::MessageSource::CLIENT, __VA_ARGS__)
#define CL_WARN(...)        ::Template::Log::Warn(Template::MessageSource::CLIENT, __VA_ARGS__)
#define CL_ERROR(...)       ::Template::Log::Error(Template::MessageSource::CLIENT, __VA_ARGS__)
