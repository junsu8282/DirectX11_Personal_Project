#pragma once

#include "Client_Defines.h"
#include "Projectile.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CSeed final : public CProjectile
{
	//public:
	//	typedef struct tagArrow_Desc : public CProjectile::PROJECTILE_DESC
	//	{
	//	}ARROW_DESC;

private:
	CSeed(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CSeed(const CSeed& rhs);
	virtual ~CSeed() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	vector<class CTrailRenderer*>		m_vecTrail = {};
	_uint								m_iCnt = { 0 };
	_float								m_fLifeTime = { 0.f };
	_vector								m_fBeforePos = { 0.f };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	void Look_At();

	void AABB_Box_Collision();
	_bool Check_Rect(CTransform* pTransform, _float* pX, _float* pZ);

public:
	static CSeed* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END