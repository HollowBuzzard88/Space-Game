#include "pch.h"
#include "Template/Core/Log.h"

namespace Template
{
    std::deque<Message> Log::m_MessageHistory;
    std::shared_ptr<LogRenderer> Log::m_LogRenderer = nullptr;

    void Log::Init()
    {
        m_MessageHistory = std::deque<Message>();
    }
}
