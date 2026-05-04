#pragma once

#include "Client_Defines.h"
#include "BlendObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CDoorOpen final : public CBlendObject
{
public:
	enum TEXTURETYPE { TYPE_DIFFUSE, TYPE_MASK, TYPE_BRUSH, TYPE_END };

public:
	//typedef struct tagRedCircle_Desc : public CGameObject::GAMEOBJECT_DESC {
	//	_vector vPosition = {};
	//}REDCIRCLE_DESC;

private:
	CDoorOpen(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CDoorOpen(const CDoorOpen& rhs);
	virtual ~CDoorOpen() = default;

public:
	_bool Get_Render() {
		return m_isRender;
	}

	void Set_Render(_bool isRender) {
		m_isRender = isRender;
	}

	void Set_Render(_bool isRender, _bool isSound) {
		m_isRender = isRender;
		m_isSound = isSound;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom[TYPE_END] = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

private:
	_float		m_fScale = { 0.f };
	_float		m_fSpeed = { 0.f };
	_float		m_fTimeDelta = { 0.f };

	_vector		m_vColor = {};

	_bool		m_isRender = { false };

	_bool		m_isSound = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CDoorOpen* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END