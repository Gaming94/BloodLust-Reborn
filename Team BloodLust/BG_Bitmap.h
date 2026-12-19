#pragma once
class CBG_Bitmap
{
public:
	CBG_Bitmap();
	~CBG_Bitmap();
public:
	HDC GetMemDC() { return m_hMemDC; }
public:
public:
	void LoadBmp(const TCHAR* pFilePath);
	void Release();
private:
	HDC			m_hMemDC;	// 비트맵 이미지를 미리 그려넣을 메모리DC
	HBITMAP		m_bBitmap;	// 비트맵 정보를 갖고 있을 GDI Object
	HBITMAP		m_hOldBmp;
};

