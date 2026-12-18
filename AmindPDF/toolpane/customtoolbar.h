



























#pragma once

#include <afxwin.h>

class CAmdEdt_MainToolGroup;
class CMainToolbar;
class CAmdEdt_MainToolBtn;

namespace amdcustom
{
    






    void ApplyFromConfigBody(const CStringA& aBody);

    
    void Reset();

    
    BOOL Has();

    
    BOOL IsRowMode();

    



    int RowAlign();

    




    BOOL ShowLabels();

    
    const CString& Title();

    








    int GroupIndex();

    









    UINT TabId();

    





    int AppendButtons(CMainToolbar* pToolbar, CAmdEdt_MainToolGroup* pGroup);

    









    int BuildNamed(CWnd* pParent, CAmdEdt_MainToolGroup* pGroup,
                   const CStringArray& arrNames, CWnd* pTarget);

    








    void BuildRow(CWnd* pPane, CAmdEdt_MainToolGroup* pRow,
                  CMainToolbar* pSource, CWnd* pTarget);

    







    void AppendTab(CAmdEdt_MainToolGroup* pEditGroup, CWnd* pParent, CWnd* pTarget, CFont* pFont);

    











    void SyncTab(CAmdEdt_MainToolGroup* pEditGroup, CWnd* pParent, CWnd* pTarget, CFont* pFont);
}








CAmdEdt_MainToolBtn* AmdMakeAnnotSubButton(UINT uCmd, CMainToolbar* pToolbar);
