#pragma once
#include "ipdf_base.h"
class IPDF_Font;
class IPDF_Page;
class IPDF_Font;
class IPDF_Matrix;
class iAmd_XmlElement;




 


#define PARA_ALIGN_NONE			-1

#define PARA_ALIGN_LEFT			0

#define PARA_ALIGN_CENTER		1

#define PARA_ALIGN_RIGHT		2

#define PARA_ALIGN_ADJUST		3






 


#define SCRIPT_NORMAL	0

#define SCRIPT_SUPPER	1

#define SCRIPT_SUB		2





class IPDF_Paragraph
{
public:
	





	virtual void GetBBox(PDSDK_FloatBox* box) = 0;

	





	virtual int IsRotate() = 0;

	





	virtual int IsVerticalWrittingMode() = 0;

	







	virtual const wchar_t* GetText(int start_caret, int end_caret) = 0;

	







	virtual const char* GetText_UTF8(int start_caret, int end_caret) = 0;

	






	virtual int GetCurrentCaret() = 0;

	









	virtual void GetCurCaretRange(int* start_caret, int* end_caret) = 0;

	






	virtual int GetCaretAt(const PDSDK_FloatPoint* point) = 0;

	








	virtual int GetCaretPos(int caret, PDSDK_FloatPoint* top, PDSDK_FloatPoint* bottom) = 0;

	







	virtual int GetNextCaret(int caret, int direct) = 0;

	




	virtual int CountCarets() = 0;

	




	virtual int IsHeaderCaret(int caret) = 0;

	




	virtual int IsTailCaret(int caret) = 0;

	




	virtual int GetLineHeaderCaret(int caret) = 0;

	




	virtual int GetLineTailCaret(int caret) = 0;

	







	virtual int CountSelBox(int start_caret, int end_caret) = 0;

	







	virtual int GetSelBox(int index, PDSDK_FloatBox* box) = 0;
	
	
	














	virtual int InsertText(int caret, IPDF_Font* font, float font_size, unsigned int color, const wchar_t* text,
							int nBoldItalic, int nUnderlineStrikeout, int nScript, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	














	virtual int InsertText(int caret, IPDF_Font* font, float font_size, unsigned int color, const char* text_utf8, 
							int nBoldItalic, int nUnderlineStrikeout, int nScript, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	








	virtual int DeleteText(int start_caret, int end_caret, IPDF_ParaUndoItem* pUndoItem) = 0;

	







	virtual int BackSpaceAt(int caret, IPDF_ParaUndoItem* pUndoItem) = 0;

	







	virtual int InsertReturn(int caret, IPDF_ParaUndoItem* pUndoItem) = 0;

	










	virtual int SetStroke(int start_caret, int end_caret, int isStroke, unsigned int stroke_color, IPDF_ParaUndoItem* pUndoItem) = 0;

	









	virtual int SetTextColor(int start_caret, int end_caret, unsigned int color, IPDF_ParaUndoItem* pUndoItem) = 0;

	









	virtual int SetFont(int start_caret, int end_caret, IPDF_Font* font, IPDF_ParaUndoItem* pUndoItem) = 0;

	









	virtual int SetFontSize(int start_caret, int end_caret, float font_size, IPDF_ParaUndoItem* pUndoItem) = 0;

	








	virtual int SetItalic(int start_caret, int end_caret, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	








	virtual int SetBold(int start_caret, int end_caret, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	








	virtual int SetUnderline(int start_caret, int end_caret, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	








	virtual int SetStrikeout(int start_caret, int end_caret, IPDF_ParaUndoItem* pUndoItem) = 0;

	









	virtual int SetScript(int start_caret, int end_caret, int nScript, IPDF_ParaUndoItem* pUndoItem) = 0;

	






	virtual int IsBold(int caret) = 0;

	






	virtual int IsItalic(int caret) = 0;

	






	virtual int IsUnderline(int caret) = 0;

	






	virtual int IsStrikeout(int caret) = 0;

	






	virtual int IsSupperScript(int caret) = 0;

	






	virtual int IsSubScript(int caret) = 0;
	
	






	virtual IPDF_Font* GetFont(int caret) = 0;

	






	virtual float GetFontSize(int caret) = 0;

	






	virtual unsigned int GetFontColor(int caret) = 0;

	






	virtual float GetCharSpace(int caret) = 0;

	






	virtual float GetWordSpace(int caret) = 0;

	






	virtual float GetLineSpace() = 0;

	






	virtual float GetHorzScale() = 0;

	








	virtual void SetCharSpace(int start_caret, int end_caret, float space, IPDF_ParaUndoItem* pUndoItem) = 0;

	








	virtual void SetWordSpace(int start_caret, int end_caret, float space, IPDF_ParaUndoItem* pUndoItem) = 0;

	








	virtual void SetLineSpace(int start_caret, int end_caret, float space, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	virtual void SetCharHorzScale(int start_caret, int end_caret, float scale, IPDF_ParaUndoItem* pUndoItem) = 0;

	






	virtual int GetAlign(int caret) = 0;

	








	virtual void SetAlign(int start_caret, int end_caret, int align, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	







	virtual void Offset(float dx, float dy, IPDF_ParaUndoItem* pUndoItem) = 0;

	






	virtual void Transform(IPDF_Matrix* matrix, IPDF_ParaUndoItem* pUndoItem) = 0;

	







	virtual void ResizeWidth(int leftside_or_rightsize, float dx, IPDF_ParaUndoItem* pUndoItem) = 0;
	

	





	virtual unsigned short GetCharUnicode(int caret) = 0;

	





	virtual int GetCharsetAt(int caret) = 0;

	









	virtual int MoveLines(int start_caret, int end_caret, float xOffset, float yOffset) = 0;

	
	virtual iAmd_XmlElement* ToXML(const wchar_t* temp_font_file) = 0;

	
	virtual void GenerateForm() = 0;


	







	virtual void GetSentenceRange(int caret, int& start_caret, int& end_caret) = 0;

	







	virtual void GetInnerParaRange(int caret, int& start_caret, int& end_caret) = 0;

	














	virtual int ReplaceTexts(int start_caret, int end_caret,
		const wchar_t* new_text, IPDF_Font* pSubstFont, int& caret_anchor, 
		float font_size, unsigned int font_color, int font_bold, int font_italic, 
		IPDF_ParaUndoItem* pUndoItem) = 0;
	
	virtual unsigned long GetZOrder() = 0;

	virtual void SetFiexdWidth(float fixed_width) = 0;

	virtual int CountLines() = 0;
	virtual int CountSubParagraphs() = 0;
	virtual void GetSubPragraphPos(int iSub, PDSDK_FloatBox* box_para, int& start_caret, int& end_caret) = 0;
};


class IPDF_Table
{
public:

	virtual void GetBBox(PDSDK_FloatRect* pBBox) = 0;
	virtual int GetRowCount() = 0;
	virtual int GetRowBBox(int iRow, PDSDK_FloatRect* pBBox) = 0;
	virtual int GetCellCount(int iRow) = 0;
	virtual int GetCellBBox(int iRow, int iCell, PDSDK_FloatRect* pBBox) = 0;
	virtual const wchar_t* GetCellText(int iRow, int iCell) = 0;
	virtual IPDF_Table* GetCellTable(int iRow, int iCell) = 0;
};


class IPDF_LogicalStructAnalyser
{
public:
	
	virtual void Release() = 0;

	






	virtual int DoAnalyse(IPDF_Page* page) = 0;

	




	virtual int GetParagraphCount() = 0;

	






	virtual IPDF_Paragraph* GetParagraph(int index) = 0;

	






	virtual IPDF_Paragraph* GetParagraph(const PDSDK_FloatPoint* point) = 0;

	








	virtual IPDF_Paragraph* NewParagraphAt(const PDSDK_FloatPoint* point, float width, float height) = 0;

	







	virtual int DeleteParagraph(IPDF_Paragraph* para, IPDF_ParaUndoItem* pUndoItem) = 0;
	
	
	virtual int GetTableCount() = 0;
	
	virtual IPDF_Table* GetTable(int index) = 0;
};

int PDF_CharsetFromUnicode(unsigned short);




 

#define PDSDK_PARA_UNDOTYPE_DELETEPARA			0 

#define PDSDK_PARA_UNDOTYPE_INSERTTEXT			1 

#define PDSDK_PARA_UNDOTYPE_DELETETEXT			2 

#define PDSDK_PARA_UNDOTYPE_FONT				3 

#define PDSDK_PARA_UNDOTYPE_FONTSIZE			4 

#define PDSDK_PARA_UNDOTYPE_COLOR				5 

#define PDSDK_PARA_UNDOTYPE_BOLD				6 

#define PDSDK_PARA_UNDOTYPE_ITALIC				7 

#define PDSDK_PARA_UNDOTYPE_UNDERLINE			8 

#define PDSDK_PARA_UNDOTYPE_STRIKEOUT			9 

#define PDSDK_PARA_UNDOTYPE_SUPPERSCRIPT		10 

#define PDSDK_PARA_UNDOTYPE_SUBSCRIPT			11 

#define PDSDK_PARA_UNDOTYPE_NOSCRIPT			12 

#define PDSDK_PARA_UNDOTYPE_CHARSPACE			13 

#define PDSDK_PARA_UNDOTYPE_WORDSPACE			14 

#define PDSDK_PARA_UNDOTYPE_LINESPACE			15 

#define PDSDK_PARA_UNDOTYPE_ALIGN				16 

#define PDSDK_PARA_UNDOTYPE_INSERTRETURN		17 

#define PDSDK_PARA_UNDOTYPE_OFFSETPARA			18 

#define PDSDK_PARA_UNDOTYPE_REPLACETEXT			19



#define PDSDK_PARA_UNDOTYPE_RESIZEWIDTH			20 





class IPDF_ParaUndoItem
{
public:
	
	virtual void					Release() = 0;
	
	virtual void					Undo(IPDF_LogicalStructAnalyser* analyser) = 0;
	
	virtual void					Redo(IPDF_LogicalStructAnalyser* analyser) = 0;
};