#pragma once
#include "Obj.h"
class CRavensternUI :
	public CObj
{
public:
	CRavensternUI();
	virtual ~CRavensternUI();
public:
	enum ID{NULL_INFO, ARMORY_INFO, TREECAMP_INFO, OUTWALL_INFO, BARROK_INFO, CASTLE_INFO, INVENTORY_INFO, ASSEMBLE_CASTLEMASTER};
public:
	void SeteID(int _eID) { eID = _eID; }
public:
	// CObj을(를) 통해 상속됨
	virtual void Init() override;
	virtual int Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	DWORD	dwOldTime;

	int		eID;
	int		m_iFrame;

	int		m_AssembleX;
	int		m_AssembleY;

	bool	Scroll_Fcls;
	bool	Scroll_Scls;

	bool	Assemble1Cls;
	bool	Assemble2Cls;

	int		FalseInventory = 0;
};

