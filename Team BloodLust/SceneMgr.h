#pragma once
class CScene;
class CSceneMgr
{
private:
	CSceneMgr();
	~CSceneMgr();
public:
	enum SCENEID {
		SCENE_LOGO,
		SCENE_SELECT,
		SCENE_TUTORIAL,
		SCENE_WORLDMAP,
		SCENE_CHPT1,
		SCENE_CHPT1_ROCO,
		SCENE_CHPT1_ROCO_DESTROY,
		SCENE_CHPT1_RAVEN,
		SCENE_CHPT1_INSIDE_RAVEN,
		SCENE_END};
public:
	void Init();
	int  Update();
	void LateUpdate();
	void Render(HDC hdc);
	void Release();
public:
	void SceneChange(SCENEID eID);
	void GameStart(HDC hdc);
public:
	static CSceneMgr* GetInstance()
	{
		if (m_pInstance == nullptr)
		{
			m_pInstance = new CSceneMgr;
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
private:
	static CSceneMgr*	m_pInstance;
	DWORD				dwBackScroll;
		
	CScene*				m_pScene;
	SCENEID				m_eCurScene;
	SCENEID				m_ePreScene;

	bool				ScrollEnding;
	bool				ScrollEnding1;
	bool				TutorialStart;
	bool				Select_Character;

	int					iframe;
};

