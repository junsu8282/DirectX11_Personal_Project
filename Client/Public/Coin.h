#pragma once

#include "Client_Defines.h"
#include "LandObject.h"

BEGIN(Engine)
class CModel;
class CShader;
class CCollider;
END

BEGIN(Client)

class CCoin final : public CLandObject
{
public:
	typedef struct tagCoin_Desc : public CLandObject::LANDOBJECT_DESC {
		_float	fDelayTime = { 0.f };
	}COIN_DESC;

private:
	CCoin(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCoin(const CCoin& rhs);
	virtual ~CCoin() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CCollider* m_pColliderCom = { nullptr };

private:
	random_device				m_RandomDevice;
	mt19937_64					m_RandomNumber;

	vector<class CTrailRenderer*>		m_vecTrail = {};

	_uint								m_iCnt = { 0 };

	_float		m_fY = { 0.f };
	_float		m_fMaxHeight = { 0.f };
	_float		m_fTimeDelta = { 0.f };
	_float		m_fDelayTime = { 0.f };
	_float		m_fChaseTime = { 0.f };
	_float		m_fChaseDelayTime = { 0.f };

	_float		m_fRandX = { 0.f };
	_float		m_fRandZ = { 0.f };

	_bool		m_isCollision = { false };
private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CCoin* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END