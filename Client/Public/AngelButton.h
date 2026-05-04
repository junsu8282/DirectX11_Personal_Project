#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CAngelButton final : public CGameObject
{
public:
	typedef struct tagAngelButtonDesc : public CGameObject::GAMEOBJECT_DESC
	{
		_float fTexIndex = { 0.f };
		_float fX = { 0.f };
		_float fY = { 0.f };
		_float fRectX = { 0.f };
		_float fRectY = { 0.f };
		_float fFontX = { 0.f };
	} ANGELBUTTON_DESC;

private:
	CAngelButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CAngelButton(const CAngelButton& rhs);
	virtual ~CAngelButton() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

private:
	_float					m_fSpeed = { 0.f };
	_float					m_fRectX = { 0.f };
	_float					m_fRectY = { 0.f };
	_float					m_fFontX = { 0.f };
	_float					m_fRouletteCnt = { 0.f };
	_float					m_fTexIndex = { 0.f };

	_float					m_fX, m_fY, m_fSizeX, m_fSizeY;
	_float					m_fModifySizeX = { 0.f }, m_fModifySizeY = { 0.f };
	_float4x4				m_WorldMatrix, m_ViewMatrix, m_ProjMatrix;

	_bool					m_isButton = { false };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CAngelButton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END