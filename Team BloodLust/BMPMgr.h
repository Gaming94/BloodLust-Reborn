#pragma once
class CBG_Bitmap;
class CBMPMgr
{
private:
	CBMPMgr();
	~CBMPMgr();
public:
	HDC FindBackGroundImage(const TCHAR* pImgKey);
	HDC FindImg(const TCHAR* pImgKey);
public:
	void InsertBackGroundBmp(const TCHAR* pFilePath, const TCHAR* pImgeKey);
	void InsertImg(const TCHAR* pFilePath, const TCHAR* pImgKey);
	void Release();

public:
	static CBMPMgr* GetInstance()
	{
		if (m_pInstance == nullptr)
		{
			m_pInstance = new CBMPMgr;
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
	static CBMPMgr*					m_pInstance;
	map<const TCHAR*, CBG_Bitmap*>	m_MapBit;
	map<const TCHAR*, CBG_Bitmap*>	m_BackGroundBit;
};

