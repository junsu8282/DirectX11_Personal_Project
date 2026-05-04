#pragma once

#include "Client_Defines.h"
#include "BlendObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
class CCollider;
END

BEGIN(Client)

class COrbit final : public CGameObject
{
public:
	typedef struct tagOrbit_Desc : public CGameObject::GAMEOBJECT_DESC {
		_float fAngle = { 0.f };
	}ORBIT_DESC;

private:
	COrbit(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	COrbit(const COrbit& rhs);
	virtual ~COrbit() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CShader*			m_pShaderCom = { nullptr };
	CTexture*			m_pTextureCom = { nullptr };
	CVIBuffer_Rect*		m_pVIBufferCom = { nullptr };
	CCollider*			m_pColliderCom = { nullptr };
	const CTransform*	m_pCameraTransformCom = { nullptr };

private:
	_float		m_fScale = { 0.f };
	_float		m_fSpeed = { 0.f };
	_float		m_fTimeDelta = { 0.f };
	_float		m_fDistance = { 0.f };
	_float		m_fAngle = { 0.f };

	_vector		m_vPosition = {};

	vector<class CTrailRenderer*>		m_vecTrail = {};
	_uint								m_iCnt = { 0 };
	_float								m_fTrailY = { 0.f };
	_float								m_fLifeTime = { 0.f };
	_vector								m_vBeforePos = { 0.f };

	_bool								m_isCollision = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	void SetUp_BillBoard();

public:
	static COrbit* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END