#pragma once

#include "agent_tool.h"


IAgentTool* CreateExportDocumentTool();

namespace AgentExportDoc
{
    bool Export(const Json::Value& args, AgentToolResult& out);
}
