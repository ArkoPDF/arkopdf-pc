#pragma once

#include "agent_tool.h"








IAgentTool* CreateDocCommandTool();

namespace AgentDocCommand
{
    bool Run(const Json::Value& args, AgentToolResult& out);
}
