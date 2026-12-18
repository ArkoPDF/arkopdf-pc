#pragma once

#include "agent_tool.h"


IAgentTool* CreateExportPdfTool();

namespace AgentExportPdf
{
    bool Export(const Json::Value& args, AgentToolResult& out);
}
