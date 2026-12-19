#pragma once
#include "Scene.h"
class CWorldMap :
	public CScene
{
public:
	CWorldMap();
	virtual ~CWorldMap();
public:
	void SetChpt1_Clear(bool _Clear) { Chpt1_Clear = _Clear; }
	void SetChpt2_Clear(bool _Clear) { Chpt2_Clear = _Clear; }
	void SetChpt3_Clear(bool _Clear) { Chpt3_Clear = _Clear; }
	void SetChpt4_Clear(bool _Clear) { Chpt4_Clear = _Clear; }
	void SetChpt5_Clear(bool _Clear) { Chpt5_Clear = _Clear; }

	bool GetChpt1_Clear() { return Chpt1_Clear; }
	bool GetChpt2_Clear() { return Chpt2_Clear; }
	bool GetChpt3_Clear() { return Chpt3_Clear; }
	bool GetChpt4_Clear() { return Chpt4_Clear; }
	bool GetChpt5_Clear() { return Chpt5_Clear; }
public:
	// CScene을(를) 통해 상속됨
	virtual void Init() override;
	virtual void Update() override;
	virtual void LateUpdate() override;
	virtual void Render(HDC hdc) override;
	virtual void Release() override;
private:
	bool Chpt1_Clear;
	bool Chpt2_Clear;
	bool Chpt3_Clear;
	bool Chpt4_Clear;
	bool Chpt5_Clear;
};

