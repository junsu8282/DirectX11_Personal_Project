#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Instance_Point;
class CTexture;
class CShader;
END

BEGIN(Client)

class CParticle_Fire final : public CGameObject
{
public:
	typedef struct tagParticle_Fire_Desc : public CGameObject::GAMEOBJECT_DESC {
		_vector vPosition = {};
		_uint	iSelectNum = { 0 };
		_float	fMaxFrame = { 0.f };
	}PARTICLE_FIRE_DESC;

private:
	CParticle_Fire(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CParticle_Fire(const CParticle_Fire& rhs);
	virtual ~CParticle_Fire() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CVIBuffer_Instance_Point*	m_pVIBufferCom = { nullptr };
	CTexture*					m_pTextureCom = { nullptr };
	CShader*					m_pShaderCom = { nullptr };

	const CTransform*			m_pCameraTransformCom = { nullptr };

private:
	_float					m_fFrame = { 0.f };
	_float					m_fMaxFrame = { 0.f };
	_vector					m_vPosition = {};

	_uint					m_iSelectNum = { 0 };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	void SetUp_BillBoard();

public:
	static CParticle_Fire* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END