#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CShield final : public CLandObject
{
public:
	typedef struct tagShield_Desc : public CLandObject::LANDOBJECT_DESC {
		_vector	vLook = {};
	}SHIELD_DESC;

private:
	CShield(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CShield(const CShield& rhs);
	virtual ~CShield() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CCollider* m_pColliderCom = { nullptr };

private:
	_float4x4 m_ShieldMatrix;
	_float	m_fAngle = { 0.f };
	_float	m_fSpeed = { 0.f };

	_vector	m_vLook = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CShield* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END