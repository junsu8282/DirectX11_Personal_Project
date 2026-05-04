#pragma once

#include "Client_Defines.h"
#include "Monster.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CPlant final : public CMonster
{
public:
	typedef struct tagPlant_Desc : public CMonster::MONSTER_DESC {
	}PlANT_DESC;

private:
	CPlant(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CPlant(const CPlant& rhs);
	virtual ~CPlant() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_LightDepth() override;

private:
	CCollider* m_pColliderCom = { nullptr };

private:
	_uint						m_iCurrentAnimation = { 0 };
	_uint						m_iPatternType = { 0 };

	_float						m_fMovingCoolTime = { 2.f };	// 움직이고 나서 쿨타임
	_float						m_fPatternTypeTime = { 0.f };
	_float						m_fPatternCoolTime = { 0.f };	// 패턴 간의 쿨타임
	_float						m_fDelayTime = { 0.f };

	_bool						m_isAttack = { false };
	_bool						m_isShoot = { false };

	_ubyte						m_eState = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

private:
	void Throw_Bullet(_float fTimeDelta);

	void Change_State();
	void Set_State();

public:
	static CPlant* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END