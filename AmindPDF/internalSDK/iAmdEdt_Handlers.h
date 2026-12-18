#pragma once

class IPDF_Annot;
class IPDF_DIBitmap;
class IPDF_PageObject;

class iAmdEdt_HandlerParam;
class iAmdEdt_PageView;
class iAmdEdt_Document;

class CDC;


class iAmdEdt_MousePointHandler;
class iAmdEdt_SelectionHandler;
class iAmdEdt_AnnotHandler;

class iAmdEdt_MousePointHandler
{
public:
protected:
	~iAmdEdt_MousePointHandler() {}
public:
	virtual CStringA	GetType() = 0;
	virtual	iAmdEdt_HandlerParam* GetObjectAtPoint(iAmdEdt_PageView *pageView, CPoint point) = 0;

public:

	virtual BOOL MousePoint_LButtonDown(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;

	virtual BOOL MousePoint_LButtonUp(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;

	virtual BOOL MousePoint_LButtonDblClk(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;

	virtual BOOL MousePoint_MouseMove(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;

	virtual BOOL MousePoint_RButtonDown(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;

	virtual BOOL MousePoint_RButtonUp(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;

	virtual BOOL MousePoint_RButtonDblClk(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, const CPoint& point) = 0;

	virtual BOOL MousePoint_MouseWheel(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param, UINT flags, short zDelta, const CPoint& point) = 0;

	virtual void MousePoint_OnMouseEnter(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param) = 0;

	virtual	void MousePoint_OnMouseExit(iAmdEdt_PageView *pageView, iAmdEdt_HandlerParam* param) = 0;
};


class iAmdEdt_SelectionHandler
{
public:
	virtual ~iAmdEdt_SelectionHandler() {}
	virtual CStringA	GetSelectionType() = 0;
	virtual BOOL CanSelectAll(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) { return FALSE; }
	virtual void DoSelectAll(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) {}
	virtual BOOL CanDelete(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) { return FALSE; }
	virtual	void DoDelete(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) {}
	virtual BOOL CanCopy(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) { return FALSE; }
	virtual void DoCopy(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) {}
	virtual BOOL CanCut(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) { return FALSE; }
	virtual void DoCut(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) {}
	virtual BOOL CanPaste(iAmdEdt_Document* document) { return FALSE; }
	virtual void DoPaste(iAmdEdt_Document* document) {}
	virtual BOOL CanOtherPaste(iAmdEdt_Document* document) { return FALSE; }


	virtual	void* RemoveSelection(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData, void * removeData) { return NULL; }
	virtual	void* AddSelection(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData, void * addData) { return NULL; }

	virtual BOOL Selection_KeyDown(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData, UINT keyCode, UINT flags) { return FALSE; }
	virtual BOOL Selection_KeyUp(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData, UINT keyCode, UINT flags) { return FALSE; }
	virtual BOOL Selection_KeyChar(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData, UINT keyChar, UINT flags) { return FALSE; }
	virtual BOOL Selection_MouseWheel(iAmdEdt_PageView* pageView, iAmdEdt_HandlerParam* selData, UINT flags, const CPoint& point) { return FALSE; }
	virtual void DoDeselectAll(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) {}
	virtual BOOL CanDeselectAll(iAmdEdt_Document* document, iAmdEdt_HandlerParam* selData) { return FALSE; }
};


#define PAGEOBJ_IMAGE	1
#define PAGEOBJ_PATH	2

#define IMGOBJ_CROPING_NONE		0
#define IMGOBJ_CROPING_LEFTTOP		1
#define IMGOBJ_CROPING_LEFTBOTTOM	2
#define IMGOBJ_CROPING_RIGHTBOTTOM	3
#define IMGOBJ_CROPING_RIGHTTOP		4
#define IMGOBJ_CROPING_LEFT			5
#define IMGOBJ_CROPING_BOTTOM		6
#define IMGOBJ_CROPING_RIGHT		7
#define IMGOBJ_CROPING_TOP			8

class iAmdEdt_ObjectHandler
{
public:
	virtual ~iAmdEdt_ObjectHandler(){}
	virtual int GetObjType() = 0;
	virtual BOOL CanAnswer(IPDF_PageObject* obj) = 0;

	virtual void RotateImg(IPDF_PageObject* obj, iAmdEdt_PageView* pageView, int angle) = 0;
	virtual void CropImg(IPDF_PageObject* obj, iAmdEdt_PageView* pageView) = 0;
	virtual IPDF_PageObject* ReplaceImg(IPDF_PageObject* obj, iAmdEdt_PageView* pageView, const CString& newImgPath) = 0;
	virtual void Export(IPDF_PageObject* obj, iAmdEdt_PageView* pageView, const CString& destJpgPath) = 0;
	virtual void Delete(IPDF_PageObject* obj, iAmdEdt_PageView* pageView) = 0;
	virtual void SetImgSize(IPDF_PageObject* obj, iAmdEdt_PageView* pageView, float w, float h) = 0;
	virtual BOOL PtInObjEditRect(IPDF_PageObject* obj, iAmdEdt_PageView* pageView, const CPoint& point) = 0;
	virtual void Object_OnDraw(IPDF_PageObject* pageObj, iAmdEdt_PageView* pageView, CDC* dc) {}
	
	virtual void Object_OnMouseEnter(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj){}
	virtual void Object_OnMouseExit(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj) {}

	
	virtual BOOL Object_OnLButtonDown(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnLButtonUp(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnLButtonDblClk(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnMouseMove(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnMouseWheel(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, short zDelta, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnRButtonDown(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnRButtonUp(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnRButtonDblClk(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Object_OnKeyDown(iAmdEdt_PageView* pageView, iAmdEdt_HandlerParam* selData, UINT keyCode, UINT flags) { return FALSE; }
	virtual BOOL Object_OnKeyUp(iAmdEdt_PageView* pageView, iAmdEdt_HandlerParam* selData, UINT keyCode, UINT flags) { return FALSE; }

	
	virtual void Object_OnMoving(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, int movingType, const CPoint& originPoint, const CPoint& oldPoint, const CPoint& newPoint, BOOL first) {}
	
	virtual void Object_OnMoved(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, int movingType, const CPoint& originPoint, const CPoint& newPoint) {}
	
	virtual void Object_CancelMoving(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, int movingType, const CPoint& originPoint, const CPoint& newPoint) {}
	virtual BOOL Object_OnResizing(iAmdEdt_PageView* pageView, IPDF_PageObject* pageObj, const CRect& oldRect, const CRect& newRect, BOOL first) { return FALSE; }
	
	virtual void Object_OnMovedOutPage(iAmdEdt_PageView* srcPageView, iAmdEdt_PageView *destPageView, IPDF_PageObject* pageObj, const CRect& originRect, const CRect& newRect) {}






};

#define ANNOT_MOVINGTYPE_NONE			0
#define ANNOT_MOVINGTYPE_MOVING			1
#define ANNOT_MOVINGTYPE_LEFTTOP		2
#define ANNOT_MOVINGTYPE_LEFTCENTER		3
#define ANNOT_MOVINGTYPE_LEFTBOTTOM		4
#define ANNOT_MOVINGTYPE_BOTTOMCENTER	5
#define ANNOT_MOVINGTYPE_RIGHTBOTTOM	6
#define ANNOT_MOVINGTYPE_RIGHTCENTER	7
#define ANNOT_MOVINGTYPE_RIGHTTOP		8
#define ANNOT_MOVINGTYPE_TOPCENTER		9
#define ANNOT_MOVINGTYPE_ROATATE		10



class iAmdEdt_AnnotHandler
{
public:
protected:
	~iAmdEdt_AnnotHandler() {}
public:
	virtual int	GetAnnotType() = 0;
	virtual CStringA GetName() = 0;
	virtual BOOL CanAnswer(IPDF_Annot* annot) { return FALSE; }
	virtual IPDF_Annot* NewAnnot(iAmdEdt_HandlerParam* createData) { return NULL; }
	virtual void RemoveAnnot(iAmdEdt_PageView* pageView, IPDF_Annot* annot) {};
	
	virtual void OnAnnotRemoved(iAmdEdt_PageView* pageView, IPDF_Annot* annot) {}
	virtual BOOL GetMovingType(iAmdEdt_PageView* pageView, IPDF_Annot* annot, const CPoint& point, int& movingType) { return FALSE; }
	
	virtual BOOL IsPointInAnnot(iAmdEdt_PageView* pageView, IPDF_Annot* annot, const CPoint& point) { return FALSE; }
	virtual void SetAnnotBorderWidth(iAmdEdt_PageView* pageView, IPDF_Annot* annot, float width);
	virtual void SetAnnotBorderColor(iAmdEdt_PageView* pageView, IPDF_Annot* annot, unsigned int  color);
	virtual void SetAnnotFillColor(iAmdEdt_PageView* pageView, IPDF_Annot* annot, unsigned int fillColor);
	virtual void SetAnnotOpacity(iAmdEdt_PageView* pageView, IPDF_Annot* annot, float op);


	virtual void Annot_OnDraw(IPDF_Annot* annot, iAmdEdt_PageView* pageView, CDC* dc) {}
	
	virtual void Annot_OnMouseEnter(iAmdEdt_PageView* pageView, IPDF_Annot* annot) {}
	virtual void Annot_OnMouseExit(iAmdEdt_PageView* pageView, IPDF_Annot* annot) {}

	
	virtual BOOL Annot_OnLButtonDown(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnLButtonUp(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnLButtonDblClk(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnMouseMove(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnMouseWheel(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, short zDelta, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnRButtonDown(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnRButtonUp(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnRButtonDblClk(iAmdEdt_PageView* pageView, IPDF_Annot* annot, UINT flags, const CPoint& point) { return FALSE; }
	virtual BOOL Annot_OnKeyDown(iAmdEdt_PageView* pageView, iAmdEdt_HandlerParam* selData, UINT keyCode, UINT flags){ return FALSE; }
	virtual BOOL Annot_OnKeyUp(iAmdEdt_PageView* pageView, iAmdEdt_HandlerParam* selData, UINT keyCode, UINT flags){ return FALSE; }

	
	virtual BOOL Annot_OnReturn(iAmdEdt_PageView* pageView, IPDF_Annot* annot) { return FALSE; }

	
	virtual void Annot_OnMoving(iAmdEdt_PageView* pageView, IPDF_Annot* annot, int movingType, const CPoint& originPoint, const CPoint& oldPoint, const CPoint& newPoint, BOOL first) {}
	
	virtual void Annot_OnMoved(iAmdEdt_PageView* pageView, IPDF_Annot* annot, int movingType, const CPoint& originPoint, const CPoint& newPoint) {}
	
	virtual void Annot_CancelMoving(iAmdEdt_PageView* pageView, IPDF_Annot* annot, int movingType, const CPoint& originPoint, const CPoint& newPoint) {}
	virtual BOOL Annot_OnResizing(iAmdEdt_PageView* pageView, IPDF_Annot* annot, const CRect& oldRect, const CRect& newRect, BOOL first) { return FALSE; }
	
	virtual void Annot_OnMovedOutPage(iAmdEdt_PageView* srcPageView, iAmdEdt_PageView *destPageView, IPDF_Annot* annot, const CRect& originRect, const CRect& newRect){}
	
	virtual void CloseContextPane() {}
	virtual void SetSelection(iAmdEdt_PageView* pageView, IPDF_Annot* annot, BOOL showPane) {}
};