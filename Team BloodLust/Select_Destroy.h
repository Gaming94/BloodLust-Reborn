#pragma once
#include "Obj.h"
class CSelect_Destroy :
	public CObj
{
public:
	CSelect_Destroy();
	virtual ~CSelect_Destroy();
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
private:
	TCHAR*		m_FrameKey;
	TCHAR*		m_DownFrameKey;

	int			m_iDrawID;
	bool		m_YorNo;
};

