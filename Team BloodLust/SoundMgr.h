#pragma once
class CSoundMgr
{
public:
	CSoundMgr();
	~CSoundMgr();
public:
	enum CHANNEL_ID {BGM, SOUNDEFFECT, SOUNDEFFECT1, SOUNDEFFECT2, MAX_CHANNEL = 500};
public:
	void Init();
	void UpdateSound();
	void PlaySound(const TCHAR* pSoundKey, CHANNEL_ID eID);
	void PlayBGM(const TCHAR* pSoundKey);
	void StopSound(CHANNEL_ID eID);
	void StopAll();
	void Release();
public:
	static CSoundMgr* GetInstance()
	{
		if (m_pInstance == nullptr)
		{
			m_pInstance = new CSoundMgr;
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
	void LoadSoundFile();
private:
	static CSoundMgr* m_pInstance;
	map<const TCHAR*, FMOD_SOUND*>	m_MapSound; // FMOD_SOUND: 사운드 파일에 대한 정보를 갖는 구조체.

	// FMOD_CHANNEL: 사운드를 재생하고 관리하는 역할. ex) 볼륨 조절 등.
	FMOD_CHANNEL*	m_pChannelArr[MAX_CHANNEL];

	// FMOD_SYSTEM: FMOD_SOUND과 FMOD_CHANNEL을 총괄 관리하는 객체.
	FMOD_SYSTEM*	m_pSystem;
};

