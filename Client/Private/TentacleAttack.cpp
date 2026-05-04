#include "TentacleAttack.h"
#include "Player.h"

CTentacleAttack::CTentacleAttack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CMonster{ pDevice, pContext }
{
}

CTentacleAttack::CTentacleAttack(const CTentacleAttack& rhs)
	: CMonster{ rhs }
{
}

HRESULT CTentacleAttack::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTentacleAttack::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		TENTACLEATTACK_DESC* pTentacleAttDesc = (TENTACLEATTACK_DESC*)pArg;

		m_vPosition = pTentacleAttDesc->vPosition;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_vPosition.y = -2.0f;
	m_fSpeed = 10.f;
	m_fSpeedIncreaseRate = 1.5f;
	m_fLifeTime = 1.f;
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);

	m_pGameInstance->PlaySoundW(TEXT("BulletCreate2008003.wav"), CSound::BOSS, 1.f);

	return S_OK;
}

_bool CTentacleAttack::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	if (true == m_isCollision)
	{
		m_fHitTime += fTimeDelta;
		if (2.f < m_fHitTime)
		{
			m_fHitTime = 0.f;
			m_isCollision = false;
		}
	}

	if (0 > m_vPosition.y)
	{
		m_fSpeed *= pow(m_fSpeedIncreaseRate, fTimeDelta);
		m_vPosition.y += fTimeDelta * m_fSpeed;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);
	}
	
	if (0.f <= m_fLifeTime)
		m_fLifeTime -= fTimeDelta;
	else
		m_isDead = true;

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CTentacleAttack::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);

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
}

HRESULT CTentacleAttack::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", (_uint)i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}

#ifdef _DEBUG
    m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT CTentacleAttack::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Model_Monster_TentacleAttack"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_Sphere::BOUNDING_SPHERE_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.fRadius = 0.6f;
	ColliderDesc.vCenter = _float3(0.f, 2.f, 0.f);

	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CTentacleAttack::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	return S_OK;
}

CTentacleAttack* CTentacleAttack::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTentacleAttack* pInstance = new CTentacleAttack(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CTentacleAttack"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CTentacleAttack::Clone(void* pArg)
{
	CTentacleAttack* pInstance = new CTentacleAttack(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CTentacleAttack"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CTentacleAttack::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);
}
