#pragma once

#include "Client_Defines.h"
#include "BlendObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CTrailRenderer final : public CBlendObject
{
public:
	typedef struct tagTrailDesc : public CGameObject::GAMEOBJECT_DESC
	{
		_float	fMaxLifeTime = { 0.f };
		_float3 vScale = {};
		wstring strComponentTag = {};
	}TRAIL_DESC;

private:
	CTrailRenderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTrailRenderer(const CTrailRenderer& rhs);
	virtual ~CTrailRenderer() = default;

public:
	void Set_Trail(_fvector vPos, _fvector vLook, _float3 fColorRGB = _float3(1.f, 1.f, 1.f), _float fAlpha = 0.3f);

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CVIBuffer_Terrain* m_pVIBufferCom = { nullptr };
	const CTransform* m_pCameraTransformCom = { nullptr };

private:
	_float		m_fLifeTime = { 0.f };
	_float		m_fMaxLifeTime = { 0.f };
	_vector		m_vColor = { 0.f };
	_float		m_fColorR = { 0.f };
	_float		m_fAlpha = { 0.f };

	wstring		m_strComponentTag = { L"" };

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

	void SetUp_BillBoard();

public:
	static CTrailRenderer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END