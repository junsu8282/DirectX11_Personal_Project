#include "RedCircle.h"
#include "TentacleAttack.h"

CRedCircle::CRedCircle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CBlendObject{ pDevice, pContext }
{
}

CRedCircle::CRedCircle(const CRedCircle& rhs)
	: CBlendObject{ rhs }
{
}

HRESULT CRedCircle::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CRedCircle::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		REDCIRCLE_DESC* pRedCircle_Desc = (REDCIRCLE_DESC*)pArg;

		m_fPosY = pRedCircle_Desc->fPosY;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_pTransformCom->Turn(XMVectorSet(1.f, 0.f, 0.f, 0.f), 1.f);
	//m_pTransformCom->Set_Scaled(1.f, 1.f, 1.f);
	m_vColor = XMVectorSet(1.f, 0.f, 0.f, 1.f);
	m_fAlpha = 0.01f;
	m_fSpeed = 2.f;

	m_isDead = true;

	return S_OK;
}

_bool CRedCircle::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_NOEVENT;

	if (2.f > m_fScale)
		m_fScale += fTimeDelta * m_fSpeed;
	else
	{
		CTentacleAttack::TENTACLEATTACK_DESC TentacleAtt_Desc = {};

		TentacleAtt_Desc.vPosition = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_TentacleAtt"), TEXT("Prototype_GameObject_Monster_TentacleAttack"), &TentacleAtt_Desc)))
			return OBJ_NOEVENT;

		m_isDead = true;
	}

	Compute_ViewZ();

	return OBJ_NOEVENT;
}

void CRedCircle::Late_Tick(_float fTimeDelta)
{
	if (m_isDead)
		return;

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_BLEND, this);
}

HRESULT CRedCircle::Render()
{
	if (m_isDead)
		return S_OK;

	m_pTextureCom = m_pTextureRedCircle2Com;
	Render_Again(0, m_fScale);

	m_pTextureCom = m_pTextureRedCircle1Com;
	Render_Again(3, 2.f);

	return S_OK;
}

HRESULT CRedCircle::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_RedCircle"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureRedCircle1Com)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_RedCircle_2"),
		TEXT("Com_Texture1"), (CComponent**)&m_pTextureRedCircle2Com)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CRedCircle::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(_vector))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(_float))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

HRESULT CRedCircle::Render_Again(_uint iPass, _float fScale)
{
	m_pTransformCom->Set_Scaled(fScale, fScale, fScale);

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(iPass)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

CRedCircle* CRedCircle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CRedCircle* pInstance = new CRedCircle(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CRedCircle"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CRedCircle::Clone(void* pArg)
{
	CRedCircle* pInstance = new CRedCircle(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CRedCircle"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CRedCircle::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureRedCircle1Com);
	Safe_Release(m_pTextureRedCircle2Com);
	Safe_Release(m_pVIBufferCom);
}
