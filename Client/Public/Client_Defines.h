#pragma once

#include "GameInstance.h"

namespace Client
{
	enum LEVEL { LEVEL_STATIC, LEVEL_LOADING, LEVEL_LOGO, LEVEL_LOBBY, 
		LEVEL_GAMEPLAY, LEVEL_STAGE1, LEVEL_STAGE2, LEVEL_STAGE3, LEVEL_STAGE4, LEVEL_STAGE5, LEVEL_STAGE6, LEVEL_STAGE7, LEVEL_STAGE8, LEVEL_STAGE9, LEVEL_STAGE10,
		LEVEL_END };

	const unsigned int	g_iWinSizeX = 360;
	const unsigned int	g_iWinSizeY = 720;
}

extern HWND g_hWnd;
extern HINSTANCE g_hInst;
extern _uint g_eLevel;

using namespace std;
using namespace Client;

#define OBJ_NOEVENT 0
#define OBJ_DEAD 1

#define WALL_UP 25.5f
#define WALL_DOWN 0.5f
#define WALL_LEFT 3.5f
#define WALL_RIGHT 14.5f