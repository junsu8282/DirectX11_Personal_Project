#include "Orbit.h"
#include "Player.h"
#include "TrailRenderer.h"
#include "Stone_Golem.h"
#include "Treant.h"
#include "Plant.h"
#include "Bat.h"
#include "Micro_Skeleton.h"
#include "Tentacle.h"

COrbit::COrbit(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

COrbit::COrbit(const COrbit& rhs)
	: CGameObject{ rhs }
{
}

HRESULT COrbit::Initialize_Prototype()
{
	return S_OK;
}

HRESULT COrbit::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 1.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		ORBIT_DESC* pOrbitDesc = (ORBIT_DESC*)pArg;

		m_fAngle = pOrbitDesc->fAngle;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fDistance = 4.f;
	m_fScale = 0.5f;
	m_fSpeed = 150.f;

	m_vBeforePos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);

	// 트레일 풀링
	for (size_t i = 0; i < 2; i++)
	{
		CTrailRenderer::TRAIL_DESC TrailDesc = {};
		TrailDesc.fMaxLifeTime = 0.1f;
		TrailDesc.vScale = { 4.f, 1.f, 1.f };
		TrailDesc.strComponentTag = TEXT("Prototype_Component_Texture_Orbit_Trail");

		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Trail"), TEXT("Prototype_GameObject_Effect_Trail"), &TrailDesc)))
			return E_FAIL;

		list<CGameObject*>* pList = m_pGameInstance->Get_Layer(LEVEL_STATIC, TEXT("Layer_Trail"))->Get_List();

		if (nullptr != pList)
		{
			auto iter = pList->end();
			--iter;

			CTrailRenderer* pTrail = dynamic_cast<CTrailRenderer*>((*iter));
			m_vecTrail.emplace_back(pTrail);
			Safe_AddRef(pTrail);
		}
	}

	return S_OK;
}

_bool COrbit::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fAngle += fTimeDelta * m_fSpeed;

	CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));

	if (nullptr == pPlayerTransform)
		return OBJ_NOEVENT;
	_vector vPlayerPos = pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION);

	vPlayerPos.m128_f32[0] = vPlayerPos.m128_f32[0] + (m_fDistance * sin(XMConvertToRadians(m_fAngle)));
	vPlayerPos.m128_f32[1] = 1.f;
	vPlayerPos.m128_f32[2] = vPlayerPos.m128_f32[2] - (m_fDistance * cos(XMConvertToRadians(m_fAngle)));

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);

	_vector vLook = XMVector3Normalize(m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION) - m_vBeforePos);
	_vector vPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION) - vLook * 1.1f;
	m_vecTrail[m_iCnt]->Set_Trail(vPos, vLook);
	++m_iCnt;
	if (2 <= m_iCnt)
		m_iCnt = 0;

	m_vBeforePos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void COrbit::Late_Tick(_float fTimeDelta)
{
	m_fTimeDelta += fTimeDelta;
	if (1.f < m_fTimeDelta)
	{
		m_isCollision = false;
		m_fTimeDelta = 0.f;
	}

	SetUp_BillBoard();
	m_pTransformCom->Set_Scaled(m_fScale, m_fScale, m_fScale);

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONLIGHT, this);

	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pLayer)
		return;

	size_t iNumMonster = pLayer->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; ++i)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), TEXT("Com_Collider"), (_uint)i))))
		{
			if (false == m_isCollision)
			{
				m_isCollision = true;

				// 사운드
				m_pGameInstance->StopSound(CSound::MONSTER_HIT);
				m_pGameInstance->PlaySoundW(TEXT("Hitted_Body2100001.wav"), CSound::MONSTER_HIT, 1.f);

				CMicro_Skeleton* pMicroSkeleton = dynamic_cast<CMicro_Skeleton*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
				if (nullptr != pMicroSkeleton)
					pMicroSkeleton->Set_FreezeCnt();

				CStone_Golem* pStoneGolem = dynamic_cast<CStone_Golem*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
				if (nullptr != pStoneGolem)
					pStoneGolem->Set_FreezeCnt();

				CTreant* pTreant = dynamic_cast<CTreant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
				if (nullptr != pTreant)
					pTreant->Set_FreezeCnt();

				CBat* pBat = dynamic_cast<CBat*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
				if (nullptr != pBat)
					pBat->Set_FreezeCnt();

				CPlant* pPlant = dynamic_cast<CPlant*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
				if (nullptr != pPlant)
					pPlant->Set_FreezeCnt();

				CTentacle* pTentacle = dynamic_cast<CTentacle*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Monster"), (_uint)i));
				if (nullptr != pTentacle)
					pTentacle->Set_FreezeCnt();
			}
		}
	}
}

HRESULT COrbit::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

#ifdef _DEBUG
	m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT COrbit::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Orbit"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	/* 로컬상의 정보를 셋팅한다. */
	m_pTransformCom->Get_Scaled();
	/* Com_Collider */
	CBounding_Sphere::BOUNDING_SPHERE_DESC		ColliderDesc{};

	ColliderDesc.fRadius = 0.8f;
	ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);

	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT COrbit::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

void COrbit::SetUp_BillBoard()
{
	_matrix		ViewMatrix;

	m_pCameraTransformCom = dynamic_cast<const CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Camera"), g_strTransformTag));
	if (nullptr == m_pCameraTransformCom)
		return;

	ViewMatrix = m_pCameraTransformCom->Get_WorldMatrix();


	m_pTransformCom->Set_State(CTransform::STATE_RIGHT, ViewMatrix.r[CTransform::STATE_RIGHT]);
	m_pTransformCom->Set_State(CTransform::STATE_UP, ViewMatrix.r[CTransform::STATE_UP]);
	//m_pTransformCom->Set_State(CTransform::STATE_LOOK, ViewMatrix.r[CTransform::STATE_LOOK]);
}

COrbit* COrbit::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	COrbit* pInstance = new COrbit(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : COrbit"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* COrbit::Clone(void* pArg)
{
	COrbit* pInstance = new COrbit(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : COrbit"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void COrbit::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pColliderCom);

	for (auto iter : m_vecTrail)
		Safe_Release(iter);
	m_vecTrail.clear();
}
