#pragma once

typedef struct SObjectInfo
{
	float FX;
	float FY;
	float FCX;
	float FCY;
}INFO;

typedef struct SPlayerInfo
{
	int Succubus;
	int Incubus;
	int DepPeople;

	int HP;
};

typedef struct SCatepaultInfo
{
	int HP;
};

typedef struct tagFrame
{
	int iFrameStart;	// 스프라이트의 x축 시작점
	int iFrameEnd;		// 스프라이트의 x축 끝점
	int iFrameScene;	// 스프라이트의 y축 시작점

	DWORD dwFrameTime;	// 
	DWORD dwFrameSpd;	// 재생 속도
}FRAME;