#include "Input_Device.h"

CInput_Device::CInput_Device(void)
{
}

_bool CInput_Device::Get_DIKeyState(_ubyte byKeyID, KEY_STATE eKeyState)
{
	_byte byKey;
	byKey = m_byKeyState[byKeyID];

	switch (eKeyState)
	{
	case Engine::CInput_Device::KEY_PRESSING:
		if (byKey & 0x80)
			return true;
		return false;
		break;
	case Engine::CInput_Device::KEY_DOWN:
		// 이전에 눌림이 없음		&&	현재 눌렀음
		if (!m_byKeyStateOld[byKeyID] && (byKey & 0x80))
		{
			m_byKeyStateOld[byKeyID] = !m_byKeyStateOld[byKeyID];
			return true;
		}

		if (m_byKeyStateOld[byKeyID] && !(byKey & 0x80))
		{
			m_byKeyStateOld[byKeyID] = !m_byKeyStateOld[byKeyID];
		}
		return false;
		break;
	case Engine::CInput_Device::KEY_UP:
		// 이전에 눌렀음		&&	현재 누르지 않음
		if (m_byKeyStateOld[byKeyID] && !(byKey & 0x80))
		{
			m_byKeyStateOld[byKeyID] = !m_byKeyStateOld[byKeyID];
			return true;
		}

		if (!m_byKeyStateOld[byKeyID] && (byKey & 0x80))
		{
			m_byKeyStateOld[byKeyID] = !m_byKeyStateOld[byKeyID];
		}
		return false;
		break;
	case Engine::CInput_Device::KEY_END:
		break;
	default:
		break;
	}
}

_bool CInput_Device::Get_DIMouseState(MOUSEKEYSTATE eMouse, KEY_STATE eKeyState)
{
	_byte byMouse;
	byMouse = m_tMouseState.rgbButtons[eMouse];

	switch (eKeyState)
	{
	case Engine::CInput_Device::KEY_PRESSING:
		if (byMouse & 0x80)
			return true;
		return false;
		break;
	case Engine::CInput_Device::KEY_DOWN:
		// 이전에 눌림이 없음		&&	현재 눌렀음
		if (!m_tMouseStateOld[eMouse] && (byMouse & 0x80))
		{
			m_tMouseStateOld[eMouse] = !m_tMouseStateOld[eMouse];
			return true;
		}

		if (m_tMouseStateOld[eMouse] && !(byMouse & 0x80))
		{
			m_tMouseStateOld[eMouse] = !m_tMouseStateOld[eMouse];
		}
		return false;
		break;
	case Engine::CInput_Device::KEY_UP:
		// 이전에 눌렀음		&&	현재 누르지 않음
		if (m_tMouseStateOld[eMouse] && !(byMouse & 0x80))
		{
			m_tMouseStateOld[eMouse] = !m_tMouseStateOld[eMouse];
			return true;
		}

		if (!m_tMouseStateOld[eMouse] && (byMouse & 0x80))
		{
			m_tMouseStateOld[eMouse] = !m_tMouseStateOld[eMouse];
		}
		return false;
		break;
	case Engine::CInput_Device::KEY_END:
		break;
	default:
		break;
	}
}

HRESULT CInput_Device::Initialize(HINSTANCE hInst, HWND hWnd)
{
	// DInput 컴객체를 생성하는 함수
	if (FAILED(DirectInput8Create(hInst,
		DIRECTINPUT_VERSION,
		IID_IDirectInput8,
		(void**)&m_pInputSDK,
		nullptr)))
		return E_FAIL;

	// 키보드 객체 생성
	if (FAILED(m_pInputSDK->CreateDevice(GUID_SysKeyboard, &m_pKeyBoard, nullptr)))
		return E_FAIL;

	// 생성된 키보드 객체의 대한 정보를 컴 객체에게 전달하는 함수
	m_pKeyBoard->SetDataFormat(&c_dfDIKeyboard);

	// 장치에 대한 독점권을 설정해주는 함수, (클라이언트가 떠있는 상태에서 키 입력을 받을지 말지를 결정하는 함수)
	m_pKeyBoard->SetCooperativeLevel(hWnd, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE);

	// 장치에 대한 access 버전을 받아오는 함수
	m_pKeyBoard->Acquire();


	// 마우스 객체 생성
	if (FAILED(m_pInputSDK->CreateDevice(GUID_SysMouse, &m_pMouse, nullptr)))
		return E_FAIL;

	// 생성된 마우스 객체의 대한 정보를 컴 객체에게 전달하는 함수
	m_pMouse->SetDataFormat(&c_dfDIMouse);

	// 장치에 대한 독점권을 설정해주는 함수, 클라이언트가 떠있는 상태에서 키 입력을 받을지 말지를 결정하는 함수
	m_pMouse->SetCooperativeLevel(hWnd, DISCL_BACKGROUND | DISCL_NONEXCLUSIVE);

	// 장치에 대한 access 버전을 받아오는 함수
	m_pMouse->Acquire();


	return S_OK;
}

void CInput_Device::Tick(void)
{
	/* 키보드와 마우스가 어떤 입력상태를 가지고 있는지를 저장한ㄷ.ㅏ */
	m_pKeyBoard->GetDeviceState(256, m_byKeyState);
	//m_pKeyBoard->GetDeviceState(256, m_byKeyStateOld);
	m_pMouse->GetDeviceState(sizeof(m_tMouseState), &m_tMouseState);
}

CInput_Device* CInput_Device::Create(HINSTANCE hInst, HWND hWnd)
{
	CInput_Device* pInstance = new CInput_Device();

	if (FAILED(pInstance->Initialize(hInst, hWnd)))
	{
		MSG_BOX(TEXT("Failed to Created : CInput_Device"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CInput_Device::Free(void)
{
	Safe_Release(m_pKeyBoard);
	Safe_Release(m_pMouse);
	Safe_Release(m_pInputSDK);
}
