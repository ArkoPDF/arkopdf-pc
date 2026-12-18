#pragma once
#include "Winspool.h"

#define _USE_LQH_VIRMEM_WITH_MAP_
#include <afxtempl.h>

#ifdef _USE_LQH_VIRMEM_WITH_MAP_

template <class T_SIZE,class T_MEM,class T_KEY,class ARG_KEY>
class CPrintMem{	

protected:
	CMap <T_KEY,ARG_KEY,T_SIZE,T_SIZE>m_Map;


protected:
	T_SIZE m_dwUsed; 
	T_SIZE m_dwTotal;
	T_MEM**  m_lpMemData;  


protected:
	void  operator+(T_MEM*p_NewMem){
		
		if(this->m_lpMemData==NULL){
			m_dwUsed=0;
			m_dwTotal=256;
			m_lpMemData=new T_MEM*[m_dwTotal];	
		}		
		
		if(this->m_dwUsed>=this->m_dwTotal){
			this->ReDistributeMem();
		}
		this->m_lpMemData[this->m_dwUsed]=p_NewMem;	
		this->m_dwUsed++;
	}
	
	void  operator+(CPrintMem < T_SIZE,T_MEM,T_KEY,ARG_KEY>lpList){
		
		T_MEM ** lpMem=lpList.fnGetMemData();
		for(DWORD dw=0;dw<lpList.fnGetMemUsed();dw++){
			T_MEM * pMem=lpMem[dw];
			*this+pMem;		    			
		}
	}
	
public:    
	CPrintMem(int total=256,int used=0):m_dwUsed(used),m_dwTotal(total){
		
		m_Map.InitHashTable(257); 
		
		m_lpMemData=new T_MEM*[total];	
	}


	~CPrintMem(){
		
		this->m_Map.RemoveAll(); 
		
		this->ReleaseAll();
	}
	
	T_SIZE  GetMemUsed(){
		return this->m_dwUsed;
	}

	T_SIZE GetCount(){
		return this->GetMemUsed();
	}
	
	T_SIZE GetMemTotal(){
		return this->m_dwTotal;	
	}
	
	T_MEM** GetMemData(){
	       return this->m_lpMemData;	
	}
	

	T_MEM* GetAt(DWORD index){	     
		if(index>=this->m_dwUsed) return NULL;
		return this->m_lpMemData[index];	
	}

	T_MEM* Lookup( T_KEY key){
		T_SIZE dwValue=0;
		if(this->m_Map.Lookup(key,dwValue)){
			return this->GetAt(dwValue);
		}
		return NULL;
	}

	void Add(T_MEM*p_NewMem,T_KEY key){
	    if(p_NewMem==NULL) return;	
		
		this->m_Map.SetAt(key,this->m_dwUsed);
		
		*this+(p_NewMem);
	}


	void  ReDistributeMem(){
		
		T_MEM** pMem=this->m_lpMemData;
		this->m_lpMemData=new T_MEM*[m_dwUsed+256];
		memcpy(this->m_lpMemData,pMem,sizeof(T_MEM*)*this->m_dwUsed);  
		this->m_dwTotal=this->m_dwUsed+256;
		delete pMem;	
	}

	void ResetAll(T_MEM** lpMemData,DWORD dwTotal,DWORD dwUsed){
		this->m_lpMemData=lpMemData;
		this->m_dwTotal=dwTotal;
		this->m_dwUsed=dwUsed;	
	}
	
	void ResetUsed(DWORD dwUsed){		
		this->m_dwUsed=dwUsed;
	}

	void  ReleaseAll(){ 
		if(this->m_lpMemData==NULL) return;	
		for(T_SIZE dw=0;dw<this->m_dwUsed;dw++){
			T_MEM* pNode=this->m_lpMemData[dw];
			if(pNode!=NULL){		
				delete pNode;
			    pNode=NULL;
			}			    
		}
		delete this->m_lpMemData;
		this->ResetAll(NULL,0,0);
	}

	void DeleteListMem(){  
		
		if(this->m_lpMemData!=NULL)
	    delete this->m_lpMemData;
		this->ResetAll(NULL,0,0);
	}	

};


#else    

template <class T_SIZE,class T_MEM>
class CPrintMem{
	
protected:
	T_SIZE m_dwUsed; 
	T_SIZE m_dwTotal;
	T_MEM**  m_lpMemData;  
public:
	CPrintMem(int total=256,int used=0):m_dwUsed(used),m_dwTotal(total){
		m_lpMemData=new T_MEM*[total];	
	}
	~CPrintMem(){
	   this->ReleaseAll();
	}
	
	T_SIZE  GetMemUsed(){
		return this->m_dwUsed;
	}
	
	T_SIZE GetMemTotal(){
		return this->m_dwTotal;	
	}
	
	T_MEM** GetMemData(){
	       return this->m_lpMemData;	
	}	
	
	void  operator+(T_MEM*p_NewMem){

		if(this->m_lpMemData==NULL){
			m_dwUsed=0;
			m_dwTotal=256;
			m_lpMemData=new T_MEM*[m_dwTotal];	
		}		

		if(this->m_dwUsed>=this->m_dwTotal){
			this->ReDistributeMem();
		}
		this->m_lpMemData[this->m_dwUsed]=p_NewMem;	
		this->m_dwUsed++;
	}

	void  operator+(CPrintMem < T_SIZE,T_MEM>lpList){
		
		T_MEM ** lpMem=lpList.fnGetMemData();
		for(DWORD dw=0;dw<lpList.fnGetMemUsed();dw++){
			T_MEM * pMem=lpMem[dw];
			*this+pMem;		    			
		}
	}

	void Add(T_MEM*p_NewMem){

		 if(p_NewMem==NULL) return;		
	     *this+p_NewMem;
	}

	T_MEM* GetAt(DWORD index){	     
		if(index>=this->m_dwUsed) return NULL;
		return this->m_lpMemData[index];	
	}


	void  ReDistributeMem(){
		
		T_MEM** pMem=this->m_lpMemData;
		this->m_lpMemData=new T_MEM*[m_dwUsed+256];
		memcpy(this->m_lpMemData,pMem,sizeof(T_MEM*)*this->m_dwUsed);  
		this->m_dwTotal=this->m_dwUsed+256;
		delete pMem;	
	}

	void ResetAll(T_MEM** lpMemData,DWORD dwTotal,DWORD dwUsed){
		this->m_lpMemData=lpMemData;
		this->m_dwTotal=dwTotal;
		this->m_dwUsed=dwUsed;	
	}
	
	void ResetUsed(DWORD dwUsed){		
		this->m_dwUsed=dwUsed;
	}

	void  ReleaseAll(){ 
		if(this->m_lpMemData==NULL) return;	
		for(T_SIZE dw=0;dw<this->m_dwUsed;dw++){
			T_MEM* pNode=this->m_lpMemData[dw];
			if(pNode!=NULL){		
				delete pNode;
			    pNode=NULL;
			}			    
		}
		delete this->m_lpMemData;
		this->ResetAll(NULL,0,0);
	}

	void DeleteListMem(){  
		
		if(this->m_lpMemData!=NULL)
	    delete this->m_lpMemData;
		this->ResetAll(NULL,0,0);
	}
	

};
#endif

struct PRINTERINFO
{
	CString   csPrinterName;
	PRINTER_INFO_2 * pInfo_2;
	DEVMODE*         pDevMode;
	int				 nDmOrientation;
	BOOL			 bPCLOptimization; 
};


class CReader_PTProcess{
public:
	CReader_PTProcess();
	~CReader_PTProcess();
public:
	CDC     m_DC;     
	BYTE *  m_pAllPrinterInfo;    
	CPrintMem<DWORD,PRINTERINFO,CString,LPCWSTR> m_lpPrinterInfo;	
    CPrintMem<DWORD,PRINTERINFO,CString,LPCWSTR> m_lpPredefinePrinterInfo;
public:

	BOOL     m_bPrintToFile;      
	CString  m_DefaultPrinter;
    iAmdEdt_PrintProvider * m_pReader_PrintProvider;
public:
	void			close();
	void            SetReader_PrintProvider(iAmdEdt_PrintProvider* PrintProvider){m_pReader_PrintProvider=PrintProvider;}
	BOOL            EnumPrinterInfo();                               
	void            ReleaseAllPrinterInfo();                         
	static BOOL     IsExistPrinter();                                
	void            GetAllPrinterName(CStringArray& csArPrinterName);
	PRINTER_INFO_2 *GetPrinterInfo_2(CString csPrinterName);         
	PRINTERINFO    *LookupPrinterInfo(CString csPrinterName);        
	CString         GetPrinterStatus(CString csPrinterName);         
	CString         GetPrinterStatus(DWORD dwPrinterStatus);         
	CString         GetPrinterType  (CString csPrinterName);         
    CString         GetSysDefaultPrinter();                                 
	BOOL            SetSysDefaultPrinter(CString csPrinterName);
	CDC            *GetPrinterDC(CString csPrinterName, int nDEVMODEType=-1, int nDefaultSource=7);
	CString         LoadPTStatusString(DWORD dwStringID);
    BOOL            GetPrinterSetting(CString csPrinterName,DEVMODE &DevModeeded);
    BOOL            GetPrinterSetting(CString csPrinterName,DEVMODE &DevModeeded,DWORD Level);
	BOOL            GetPrinterSettingEx(CString csPrinterDriver,CString csPrinterName,DEVMODE* & pDevMode);
	BOOL            GetPrinterSettingEx(CString csPrinterName,DEVMODE* & pDevMode,DWORD level);

	void			GetPCLOptimizationFlag(PRINTERINFO * pPrinterInfo);			

	void			SetPrinterDevMode(PRINTERINFO *pPrinterInfo);	

	CString      GetDefaultPrinter_PTP()
	{
		m_DefaultPrinter=ChangeCasePrinter((LPCWSTR)m_DefaultPrinter);
		return  (LPCWSTR)m_DefaultPrinter;
	}
	void				SetDefaultPrinter(CString name){m_DefaultPrinter=name; }
	BOOL				IsVirtualPrinter(PRINTERINFO *pPrinterInfo);
	int					GetPSLevel1(HDC hDC);

	BOOL              m_bSetpaperSize;
	long              m_papersize;
	
	CString  LoadString(int id);
	CString  ChangeCasePrinter(CString csPrinter);
};




















