#pragma once
#include "Obj.h"
class CKnights :
	public CObj
{
public:
	CKnights();
	virtual ~CKnights();
public:
	enum STANCE{DOWN, RIGHT_DOWN};
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual void LateInit() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
public:
	void SceneChange();
private:
	STANCE		m_eCurStance;
	STANCE		m_ePreStance;

	int			m_KnightsMaxCnt;
	bool		RandMove;
};

