#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

#define UVMAX 1.f
#define TEXNUM 11.f
#define FONTX_2 20.f
#define FONTX_3 25.f
#define FONTX_4 35.f
#define FONTX_41 43.f
#define FONTX_7 56.f
#define FONTY 75.f

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CAngelSkill final : public CGameObject
{
public:
	typedef struct tagAngelSkill_Desc : public CGameObject::GAMEOBJECT_DESC
	{
		_float fTexIndex = { 0.f };
		_float fSizeX = { 0.f };
		_float fSizeY = { 0.f };
		_float fX = { 0.f };
		_float fY = { 0.f };
		_float fRectX = { 0.f };
		_float fRectY = { 0.f };
		_float fFontX = { 0.f };
	}ANGELSKILL_DESC;

private:
	CAngelSkill(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CAngelSkill(const CAngelSkill& rhs);
	virtual ~CAngelSkill() = default;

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
	_float					m_fTimeDelta = { 0.f };
	_float					m_fCnt = { 1.f };
	_float					m_fSpeed = { 0.f };
	_float					m_fRectX = { 0.f };
	_float					m_fRectY = { 0.f };
	_float					m_fFontX = { 0.f };
	_float					m_fTexIndex = { 0.f };

	_float					m_fX, m_fY, m_fSizeX, m_fSizeY;
	_float					m_fModifySizeX = { 0.f }, m_fModifySizeY = { 0.f };
	_float4x4				m_WorldMatrix, m_ViewMatrix, m_ProjMatrix;

	_bool					m_isButton = { false };
	_bool					m_isRender = { false };

	_uint					m_iTexIndex = { 0 };
	_uint					m_isSound = { false };

	_tchar					m_szSkill[MAX_PATH] = TEXT("");

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();



public:
	static CAngelSkill* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END