#pragma once
#include "Obj.h"
class CChpt1_Obj :
	public CObj
{
public:
	CChpt1_Obj();
	virtual ~CChpt1_Obj();
public:
	void SetFrame(TCHAR* pFrame) { m_pFrameKey = pFrame; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	RECT m_tRoco;
	RECT m_tRaven;

	TCHAR*		m_pFrameKey;
	int			m_iDrawID;
};

