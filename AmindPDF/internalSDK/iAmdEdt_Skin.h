#pragma once





































struct iAmdEdt_SkinValues
{
	unsigned structSize;         

	
	
	float dpiScaleX;
	float dpiScaleY;

	
	unsigned clrDlgBg;           
	unsigned clrBlockBg;         
	unsigned clrBlockBorder;     
	unsigned clrSep;             

	unsigned clrText;            
	unsigned clrTextCold;        

	unsigned clrAccent;          
	unsigned clrAccentText;      

	unsigned clrFieldBg;         
	unsigned clrFieldBorder;     
	unsigned clrFieldBorderHov;  
	unsigned clrFieldText;       

	unsigned clrBtnBg;           
	unsigned clrBtnBgHover;      
	unsigned clrBtnText;         
	unsigned clrBtnTextCold;     

	
	unsigned clrTitle;           
	unsigned clrCloseBtn;        
	unsigned clrCloseBtnHov;     
	unsigned clrCloseBtnBgHov;   

	
	
	const wchar_t* fontFamily;

	
	float fontSizeBody;          
	float fontSizeSmall;         
	float fontSizeTitle;         
	float fontSizeBtn;           
	float fontSizeField;         

	
	int cornerRadius;            
	int rowHeight;               
	int groupPadding;            
};
