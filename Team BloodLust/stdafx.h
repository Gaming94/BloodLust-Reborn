// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 또는 프로젝트 관련 포함 파일이
// 들어 있는 포함 파일입니다.
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
// Windows 헤더 파일:
#include <windows.h>

//#ifdef _DEBUG
//#pragma comment(linker, "/entry:wWinMainCRTStartup /subsystem:console")
//#endif

//메모리 누수
//#include <vld.h>

// 멀티미디어 재생에 필요한 헤더와 라이브러리
#include <Vfw.h>
#pragma comment (lib, "vfw32.lib")

// FMOD 헤더와 라이브러리
#include "fmod.h"
#pragma comment (lib, "fmodex_vc.lib")

// C 런타임 헤더 파일입니다.
#include <Windows.h>
#include <iostream>
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <list>
#include <map>
#include <algorithm>
#include <time.h>
#include <io.h>

using namespace std;

// TODO: 프로그램에 필요한 추가 헤더는 여기에서 참조합니다.
#include "Extern.h"
#include "Define.h"
#include "TypeDef.h"
#include "Enum.h"
#include "Struct.h"
#include "SafeDelete.h"

//DesignPattern
#include "AbstractFactory.h"
#include "ObjMgr.h"
#include "ColligionMgr.h"
#include "BMPMgr.h"
#include "SceneMgr.h"
#include "KeyMgr.h"
#include "ScrollMgr.h"
#include "EffectMgr.h"
#include "SoundMgr.h"

//Resource
#include "resource.h"