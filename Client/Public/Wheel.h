#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CWheel final : public CLandObject
{
private:
	CWheel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CWheel(const CWheel& rhs);
	virtual ~CWheel() = default;

public:
	void Set_Pos(_vector vPosition) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosition);
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CCollider*	m_pColliderCom = { nullptr };

	_float4		m_vPosition = {};
	_vector		m_vForwardDir = {};
	_vector		m_vSpinDir = {};
	_vector		m_vLook = {};

	_bool		m_isDir = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CWheel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END