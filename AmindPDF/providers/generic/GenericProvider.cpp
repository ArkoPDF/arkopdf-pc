#include "pch.h"
#include "arkopdf/Provider.h"
#include "GenericAccount.h"
#include "GenericCloud.h"
#include "GenericConvert.h"
#include "GenericAi.h"
#include "GenericTranslate.h"
#include "GenericOcr.h"







class CGenericProvider : public IArkoProvider
{
public:
	CGenericProvider()
		: m_cloud(&m_account)
		, m_convert(&m_account)
		, m_ai(&m_account)
		, m_translate(&m_ai)
	{
	}

	IAccountService*   Account()   override { return &m_account; }
	ICloudService*     Cloud()     override { return &m_cloud; }
	IConvertService*   Convert()   override { return &m_convert; }
	IAiService*        Ai()        override { return &m_ai; }
	ITranslateService* Translate() override { return &m_translate; }
	IOcrService*       Ocr()       override { return &m_ocr; }

private:
	CGenericAccount    m_account;
	CGenericCloud      m_cloud;
	CGenericConvert    m_convert;
	CGenericAi         m_ai;
	CGenericTranslate  m_translate;
	CGenericOcr        m_ocr;
};

IArkoProvider* CreateArkoProvider()
{
	return new CGenericProvider();
}

void DestroyArkoProvider(IArkoProvider* pProvider)
{
	delete pProvider;
}
