#pragma once
#include "Scene.h"
class CTutorial :
	public CScene
{
public:
	CTutorial();
	virtual ~CTutorial();
public:
	enum ID{TUTO_1, TUTO_2, TUTO_3, TUTO_4, TUTO_5, TUTO_6, TUTO_7, TUTO_8, TUTO_9, TUTO_10};
public:
	void Close_Scroll(HDC hdc);
	void Open_Scroll(HDC hdc);
public:
	// CScene을(를) 통해 상속됨
	virtual void Init() override;
	virtual void Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	DWORD dwOldTime;
	
	bool Scroll_View;
	bool Scroll_Complete;

	bool Open_View;
	bool Open_Complete;

	int m_TutoNum;
	int m_iFrame;
	int m_iOpenFrame;

};

