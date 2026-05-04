#include "DoorOpen.h"

CDoorOpen::CDoorOpen(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CBlendObject{ pDevice, pContext }
{
}

CDoorOpen::CDoorOpen(const CDoorOpen& rhs)
	: CBlendObject{ rhs }
{
}

HRESULT CDoorOpen::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDoorOpen::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(9.f, 0.5f, 23.f, 1.f));
	m_pTransformCom->Set_Scaled(8.f, 10.f, 10.f);
	m_pTransformCom->Turn(XMVectorSet(1.f, 0.f, 0.f, 0.f), 0.5f);

	return S_OK;
}

_bool CDoorOpen::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fTimeDelta += fTimeDelta;

	Compute_ViewZ();

	return OBJ_NOEVENT;
}

void CDoorOpen::Late_Tick(_float fTimeDelta)
{
	//m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_GLOW, this);
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_BLEND, this);
}

HRESULT CDoorOpen::Render()
{
	if (true == m_isRender)
	{
		if (false == m_isSound)
		{
			m_pGameInstance->StopSound(CSound::EFFECT_DOOR);
			m_pGameInstance->PlaySoundW(TEXT("DoorOpen.wav"), CSound::EFFECT_DOOR, 1.f);
				m_isSound = true;
		}
		if (FAILED(Bind_ShaderResources()))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(11)))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Bind_Buffers()))
			return E_FAIL;

		if (FAILED(m_pVIBufferCom->Render()))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CDoorOpen::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture_Diffuse */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_DoorOpen"),
		TEXT("Com_Texture_Diffuse"), (CComponent**)&m_pTextureCom[TYPE_DIFFUSE])))
		return E_FAIL;

	/* For.Com_Texture_Mask */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_DoorOpenMask"),
		TEXT("Com_Texture_Mask"), (CComponent**)&m_pTextureCom[TYPE_MASK])))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CDoorOpen::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	if (FAILED(m_pTextureCom[TYPE_DIFFUSE]->Bind_ShaderResources(m_pShaderCom, "g_DiffuseTexture")))
		return E_FAIL;

	if (FAILED(m_pTextureCom[TYPE_MASK]->Bind_ShaderResource(m_pShaderCom, "g_MaskTexture", 0)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_TimeDelta", &m_fTimeDelta, sizeof(_float))))
		return E_FAIL;
//if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(_vector))))
//	return E_FAIL;


	return S_OK;
}

CDoorOpen* CDoorOpen::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDoorOpen* pInstance = new CDoorOpen(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CDoorOpen"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CDoorOpen::Clone(void* pArg)
{
	CDoorOpen* pInstance = new CDoorOpen(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CDoorOpen"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CDoorOpen::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	for (size_t i = 0; i < TYPE_END; i++)
		Safe_Release(m_pTextureCom[i]);
	Safe_Release(m_pVIBufferCom);
}
