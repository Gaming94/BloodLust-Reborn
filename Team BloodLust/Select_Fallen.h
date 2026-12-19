#pragma once
#include "Obj.h"
class CSelect_Fallen :
	public CObj
{
public:
	CSelect_Fallen();
	virtual ~CSelect_Fallen();
public:
	void SetFrame(TCHAR* pFrame) { m_FrameKey = pFrame; }
	void SetDownFrame(TCHAR* pFrame) { m_DownFrameKey = pFrame; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	void DropCard();
private:
	TCHAR*		m_FrameKey;
	TCHAR*		m_DownFrameKey;

	int			m_iDrawID;
	bool		m_YorNo;
	bool		m_Select;
	bool		m_Card;
};

