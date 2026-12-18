


#include "pch.h"
#include "pdfprint.h"
#include <winspool.h>
#include "baseprinter.h"
#include "process.h"

#include "ptprocess.h"
#include "dlgprinter.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#define new DEBUG_NEW
#endif


void CPDE_PrinterRenderContext::Clear()
{
	m_pDevice = NULL;
	m_pContext = NULL;
	m_pRenderer = NULL;
	m_pAnnots = NULL;
	m_pFxgeDevice = NULL;
	m_pBitmap = NULL;
	m_pPage = NULL;
	m_nPageIndex = 0;
	m_pDisplayMatrix = NULL;
	
}

void CPDE_PrinterRenderContext::Destroy()
{
	if (m_pRenderer) {
		m_pRenderer->Release();
		m_pRenderer = NULL;
	}
	if (m_pContext) {
		m_pContext->Release();
		m_pContext = NULL;
	}
	if (m_pDevice) {
		m_pDevice->Release();
		m_pDevice = NULL;
	}
	if (m_pAnnots) {
		m_pAnnots->Release();
		m_pAnnots = NULL;
	}
	if (m_pFxgeDevice) {
		m_pFxgeDevice->Release();
		m_pFxgeDevice = NULL;
	}
	if (m_pBitmap) {
		m_pBitmap->Release();
		m_pBitmap = NULL;
	}
	if (m_pDisplayMatrix) {
		m_pDisplayMatrix->Release();
		m_pDisplayMatrix = NULL;
	}

	m_startx = 0;
	m_starty = 0;
}