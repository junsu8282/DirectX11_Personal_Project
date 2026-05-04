#ifndef InputDev_h__
#define InputDev_h__

#include "Base.h"

// 키보드와 마우스를 초기화하고 현재 입력장치의 상태를 받아온다.

BEGIN(Engine)

class CInput_Device : public CBase
{
public:
	enum KEY_STATE { KEY_FREE, KEY_PRESSING, KEY_DOWN, KEY_UP, KEY_END };
private:
	CInput_Device(void);
	virtual ~CInput_Device(void) = default;

public:
	_bool Get_DIKeyState(_ubyte byKeyID, KEY_STATE eKeyState);

	_bool Get_DIMouseState(MOUSEKEYSTATE eMouse, KEY_STATE eKeyState);
	/*{
		return m_tMouseState.rgbButtons[eMouse]; 
	}*/

	_long Get_DIMouseMove(MOUSEMOVESTATE eMouseState)
	{
		return *(((_long*)&m_tMouseState) + eMouseState);
	}

public:
	HRESULT Initialize(HINSTANCE hInst, HWND hWnd);
	void	Tick(void);
	
private:
	LPDIRECTINPUT8			m_pInputSDK = nullptr;

private:
	LPDIRECTINPUTDEVICE8	m_pKeyBoard = nullptr;
	LPDIRECTINPUTDEVICE8	m_pMouse = nullptr;
	LPDIRECTINPUTDEVICE8	m_pJoyPad = nullptr;

private:
	_byte					m_byKeyState[256]; // 키보드에 있는 모든 키값을 저장하기 위한 변수
	_bool					m_byKeyStateOld[256];

	KEY_STATE				m_eKeyState = { KEY_END };
	DIMOUSESTATE			m_tMouseState;
	_bool					m_tMouseStateOld[3];

public:
	static CInput_Device* Create(HINSTANCE hInst, HWND hWnd);
	virtual void	Free(void);
};

END
#endif // InputDev_h__