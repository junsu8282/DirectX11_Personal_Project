#pragma once

#include "Client_Defines.h"
#include "Projectile.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CArrow final : public CProjectile
{
//public:
//	typedef struct tagArrow_Desc : public CProjectile::PROJECTILE_DESC
//	{
//	}ARROW_DESC;

private:
	CArrow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CArrow(const CArrow& rhs);
	virtual ~CArrow() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_uint								m_iReflectCnt = { 0 };
	_uint								m_iRecochetCnt = { 0 };

	vector<class CTrailRenderer*>		m_vecTrail = {};

	_uint								m_iTrailCnt = { 0 };

	_float								m_fTrailY = { 0.f };
	_float								m_fTimeDelta = { 0.f };
	_float								m_HitEffectTime = { 0.f };

	// ≈∏∞Ÿ ∏ÛΩ∫≈Õ
	_bool						m_bFindMonster = { false };
	_vector						m_ShortestMonsterPos = {};
	_vector						m_pMonsterPos = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	void Look_At(_fvector vLookAt);
	void Reflect_Arrow(class CPlayer* pPlayer);
	void Ricochet();
	void Target_Monster(_uint iCnt, _float4 vPos);

	void Box_Collision();
	void AABB_ReflectBox_Collision();
	_bool Check_Rect(CTransform* pTransform, _float* pX, _float* pZ);


public:
	static CArrow* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END