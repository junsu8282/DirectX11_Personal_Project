#pragma once

#include "Client_Defines.h"
#include "Camera.h"

BEGIN(Client)

class CCamera_Free final : public CCamera
{
public:
	typedef struct tagCamera_Free : public CCamera::CAMERA_DESC
	{
		_float		fMouseSensor = { 0.0f };
	}CAMERA_FREE_DESC;

private:
	CCamera_Free(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCamera_Free(const CCamera_Free& rhs);
	virtual ~CCamera_Free() = default;

public:
	void Set_Shake(_float fIntensity, _float fDuration)
	{
		m_fIntensity = fIntensity;
		m_fDuration = fDuration;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	void CameraShaking(_float fTimeDelta);

private:
	_float			m_fMouseSensor = { 0.0f };
	_bool			m_bSwitch = { false };
	_bool			m_isView = { false };

	_float		m_fIntensity = { 0.f };			// ºŒ¿Ã≈∑ ∞≠µµ
	_float		m_fDuration = { 0.f };
	
	_float		m_fX = { 0.f };
	_float		m_fZ = { 0.f };

public:
	static CCamera_Free* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END