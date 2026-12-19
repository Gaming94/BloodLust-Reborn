#include "stdafx.h"
#include "BG_Bitmap.h"


CBG_Bitmap::CBG_Bitmap()
{
}


CBG_Bitmap::~CBG_Bitmap()
{
	Release();
}

void CBG_Bitmap::LoadBmp(const TCHAR * pFilePath)
{
	HDC hDC = GetDC(g_hWnd);

	// CreateCompatibleDC: 화면DC와 호환이 되는 메모리DC를 할당.
	m_hMemDC = CreateCompatibleDC(hDC);
	ReleaseDC(g_hWnd, hDC);

	m_bBitmap = (HBITMAP)LoadImage(nullptr, pFilePath, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);

	// 메모리DC에 불러온 비트맵을 미리 그려넣자!
	m_hOldBmp = (HBITMAP)SelectObject(m_hMemDC, m_bBitmap);
}

void CBG_Bitmap::Release()
{
	// 순서 주의!
	SelectObject(m_hMemDC, m_hOldBmp);
	DeleteObject(m_bBitmap);
	DeleteDC(m_hMemDC);
}
