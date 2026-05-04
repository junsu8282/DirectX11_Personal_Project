#pragma once

#include "Client_Defines.h"
#include "GameObject.h"
#include "Layer.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CProjectile abstract : public CGameObject
{
public:
	typedef struct tagProjectileDesc : public CGameObject::GAMEOBJECT_DESC
	{
		_float4 vPosition = { 0.f, 0.f, 0.f, 0.f};
		_vector vLook = {};
		_float	fAngle = { 0.f };
		_float	fLeft = { 0.f }, fRight = { 0.f }, fUp = { 0.f }, fDown = { 0.f };
	}PROJECTILE_DESC;

protected:
	CProjectile(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CProjectile(const CProjectile& rhs);
	virtual ~CProjectile() = default;

public:
	_float4 Get_Pos() {
		return m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	}

	void Set_Pos(_vector vPosition) {
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosition);
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

protected:
	CModel*		m_pModelCom = { nullptr };
	CShader*	m_pShaderCom = { nullptr };
	CCollider*	m_pColliderCom = { nullptr };

protected:
	_float					m_fLifeTime = { 0.f };
	_float					m_fAngle = { 0.f };

	_float4					m_vPosition = {};

	_vector					m_vLook = {};
	_vector					m_vColor = {};

	_bool								m_isCollision = { false };

public:
	virtual CGameObject* Clone(void* pArg) override = 0;
	virtual void Free() override;
};

END
