#pragma once

#include "agent_tool.h"








namespace AgentRename
{
    
    bool Propose(const Json::Value& args, Json::Value& out,
                 CString& csErrorCode, CString& csErrorMsg);

    
    bool Apply(const Json::Value& args, Json::Value& out,
               CString& csErrorCode, CString& csErrorMsg);

    
    bool Undo(const CString& csJournalId, Json::Value& out,
              CString& csErrorCode, CString& csErrorMsg);

    
    CString JournalDir();
}
