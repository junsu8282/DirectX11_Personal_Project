#include "Area.h"
#include "Player.h"

CArea::CArea(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CBlendObject{ pDevice, pContext }
{
}

CArea::CArea(const CArea& rhs)
	: CBlendObject{ rhs }
{
}

HRESULT CArea::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CArea::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		AREA_DESC* pAreaDesc = (AREA_DESC*)pArg;

		m_pTransformCom->Set_State(CTransform::STATE_POSITION, pAreaDesc->vPosition);
		m_isType = pAreaDesc->isType;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_pTransformCom->Turn(XMVectorSet(1.f, 0.f, 0.f, 0.f), 1.f);

	if(true == m_isType)
	{
		m_pTransformCom->Set_Scaled(3.f, 3.f, 3.f); // 지형 파괴
	}
	else
	{
		m_fAlpha = 0.1f;
		m_pTransformCom->Set_Scaled(4.f, 4.f, 4.f); // 불 장판
	}

	m_vColor = XMVectorSet(0.f, 0.f, 0.f, 1.f);

	return S_OK;
}

_bool CArea::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	if (true == m_isCollision)
	{
		m_fHitTime += fTimeDelta;
		if (1.f < m_fHitTime)
		{
			m_fHitTime = 0.f;
			m_isCollision = false;
		}
	}

	m_fLifeTime += fTimeDelta;

	if (true == m_isType)
	{
		if (1.5f < m_fLifeTime)
			m_isDead = true;
	}
	else
	{
		if (5.f < m_fLifeTime)
			m_isDead = true;

		Compute_ViewZ();
	}

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CArea::Late_Tick(_float fTimeDelta)
{
	if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), TEXT("Com_Collider")))))
	{
		if (false == m_isCollision)
		{
			m_isCollision = true;

			// 사운드
			m_pGameInstance->StopSound(CSound::PLAYER_HIT);
			m_pGameInstance->PlaySoundW(TEXT("BodyHit4100001.wav"), CSound::PLAYER_HIT, 1.f);

			CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
			if (nullptr != pPlayer)
				pPlayer->Set_HitCnt();
		}
	}

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_BLEND, this);
}

HRESULT CArea::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (true == m_isType)
	{
		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(m_pShaderCom->Begin(3)))
			return E_FAIL;
	}

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

#ifdef _DEBUG
	m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT CArea::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	if (true == m_isType)
	{
		/* For.Com_Texture */
		if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_GroundBreak"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}
	else
	{
		/* For.Com_Texture */
		if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_Fire_Area"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_Sphere::BOUNDING_SPHERE_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
	ColliderDesc.fRadius = 0.5f;

	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CArea::Bind_ShaderResources()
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

CArea* CArea::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CArea* pInstance = new CArea(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CArea"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CArea::Clone(void* pArg)
{
	CArea* pInstance = new CArea(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CArea"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CArea::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);
	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
