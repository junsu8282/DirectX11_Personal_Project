#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Instance_Point;
class CTexture;
class CShader;
END

BEGIN(Client)

class CParticle_Dust final : public CGameObject
{
public:
	typedef struct tagParticle_Dust_Desc : public CGameObject::GAMEOBJECT_DESC {
		_vector vPosition = {};
	}PARTICLE_DUST_DESC;

private:
	CParticle_Dust(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CParticle_Dust(const CParticle_Dust& rhs);
	virtual ~CParticle_Dust() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CVIBuffer_Instance_Point* m_pVIBufferCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

private:
	_vector		m_vPosition = {};

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CParticle_Dust* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END