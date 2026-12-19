#pragma once
class CObjMgr
{
private:
	CObjMgr();
	~CObjMgr();
public:
	void AddObject(CObj* pObj, ObjID::ID eID);
	void AddObject(CObj* pObj, ObjID::ID eID, float _x, float _y);
public:
	int  Update();
	void LateUpdate();
	void Render(HDC hdc);
	void Release();
public:
	CObj* GetAlponso()		{ return m_Objlist[ObjID::OBJ_ALPONSO].front(); }
	CObj* GetCastleMaster() { return m_Objlist[ObjID::OBJ_CASTLEMASTER].front(); }


public:
	static CObjMgr* GetInstance()
	{
		if (m_pInstance == nullptr)
		{
			m_pInstance = new CObjMgr;
		}
		return m_pInstance;
	}

	void DestroyInstance()
	{
		if (m_pInstance != nullptr)
		{
			delete m_pInstance;
			m_pInstance = nullptr;
		}
	}
public:
	static CObjMgr* m_pInstance;
	OBJLIST			m_Objlist[ObjID::OBJ_END];

	bool m_Stop = 0;
};

