#pragma once

#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CShader;
class CTexture;
class CVIBuffer_Rect;
END

BEGIN(Client)

class CMonsterHpBar final : public CGameObject
{
public:
	//typedef struct tagMonsterHpDesc : public CGameObject::PARTOBJECT_DESC
	//{
	//}MONSTERHP_DESC;

private:
	CMonsterHpBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMonsterHpBar(const CMonsterHpBar& rhs);
	virtual ~CMonsterHpBar() = default;

public:
	void Set_Pos(_fvector vPos) {
		m_vMonsterPos = vPos;
	}

	void Set_Hp(_bool isHitHp) {
		m_isHitHp = isHitHp;
	}

	void Set_MaxHp(_uint MonsterHp) {
		m_iMonsterHp = MonsterHp;
	}

	_uint Get_Hp() {
		return m_iMonsterHp;
	}

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual _bool Tick(_float fTimeDelta) override;
	virtual void Late_Tick(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	HRESULT Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY);

private:
	CShader* m_pShaderCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CTexture* m_pTextureBgCom = { nullptr };
	CTexture* m_pTextureHpCom = { nullptr };
	CTexture* m_pTextureReduceCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

private:
	_float					m_fX, m_fY, m_fSizeX, m_fSizeY;
	_float					m_fHpX, m_fHpY, m_fHpSizeX, m_fHpSizeY;
	_float					m_fReduceX, m_fReduceY, m_fReduceSizeX, m_fReduceSizeY;

	_float4x4				m_WorldMatrix, m_ViewMatrix, m_ProjMatrix;

	// 체력바
	_float					m_fUpdateHpX = { 0.f };
	_float					m_fMaxHpX = { 0.f };
	_float					m_fUpdateHpPosX = { 0.f };

	// 감소바
	_float					m_fUpdateReduceX = { 0.f };
	_float					m_fMaxReduceX = { 0.f };
	_float					m_fUpdateReducePosX = { 0.f };

	_float					m_fTimeDelta = { 0.f };
	_float					m_fDelayTime = { 0.f };
	_float					m_fFontTime = { 0.f };

	_uint					m_iMonsterHp = { 0 };

	_float3					m_vScreenPos = {};
	_float					m_fFontX = { 0.f }, m_fFontY = { 0.f };

	_bool					m_isDecrease = { false };
	_bool					m_isReduceDecrease = { false };
	_bool					m_isHitHp = { false };
	_bool					m_isFont = { false };

	_vector					m_vMonsterPos = {};

private:
	_tchar					m_szDamage[MAX_PATH] = TEXT("");

private:
	HRESULT Add_Components();
	HRESULT Bind_ShaderResources();

public:
	static CMonsterHpBar* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END