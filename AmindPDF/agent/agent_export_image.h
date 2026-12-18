#pragma once

#include "agent_tool.h"


IAgentTool* CreateExportImageTool();

namespace AgentExportImage
{
    bool Export(const Json::Value& args, AgentToolResult& out);
}
