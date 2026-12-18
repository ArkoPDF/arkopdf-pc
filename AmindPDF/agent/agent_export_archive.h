#pragma once

#include "agent_tool.h"


IAgentTool* CreateExportArchiveTool();

namespace AgentExportArchive
{
    bool Export(const Json::Value& args, AgentToolResult& out);
}
