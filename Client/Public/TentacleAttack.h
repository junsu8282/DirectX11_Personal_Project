#pragma once

#include "Client_Defines.h"
#include "Monster.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CTentacleAttack final : public CMonster
{
public:
	typedef struct tagTentacleAtt_Desc : public CMonster::MONSTER_DESC {
	}TENTACLEATTACK_DESC;

private:
	CTentacleAttack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTentacleAttack(const CTentacleAttack& rhs);
	virtual ~CTentacleAttack() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CCollider* m_pColliderCom = { nullptr };

private:
	_float4 m_vPosition = {};

	_float m_fUp = { 0.f };
	_float m_fLifeTime = { 0.f };
	_float m_fSpeed = { 0.f };
	_float m_fSpeedIncreaseRate = { 0.f };
	_float m_fHitTime = { 0.f };

	_bool m_isCollision = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CTentacleAttack* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END