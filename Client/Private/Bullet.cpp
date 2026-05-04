#include "Bullet.h"
#include "Area.h"
#include "Particle_Fire.h"
#include "Particle_Red.h"
#include "TrailRenderer.h"
#include "Player.h"

CBullet::CBullet(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CGameObject{ pDevice, pContext }
{
}

CBullet::CBullet(const CBullet& rhs)
    : CGameObject{ rhs }
{
}

HRESULT CBullet::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CBullet::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		BULLET_DESC* pBulletDesc = (BULLET_DESC*)pArg;

		//pBulletDesc->fSpeedPerSec = 16.f;
		pBulletDesc->fRotationPerSec = XMConvertToRadians(90.0f);
		m_fSpeed = pBulletDesc->fSpeedPerSec;
		m_vPosition = pBulletDesc->vPosition;
		m_vLook = pBulletDesc->vLook;
		m_fMaxHeight = pBulletDesc->fMaxHeight;
		m_fMaxTime = pBulletDesc->fMaxTime;
		m_fAngle = pBulletDesc->fAngle;
		m_fPosY = pBulletDesc->fPosY;
		m_isRandom = pBulletDesc->isRandom;
		m_iBulletType = pBulletDesc->iBulletType;
	}

	if(0 == m_iBulletType)
		m_strComponentTag = TEXT("Prototype_Component_Texture_Bullet");
	else if(1 == m_iBulletType)
		m_strComponentTag = TEXT("Prototype_Component_Texture_Fire_Bullet");

	if (FAILED(Add_Components()))
		return E_FAIL;

	//Look_At();

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);

	CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
	if (nullptr == pPlayerTransform)
		return E_FAIL;

	m_vEndPos = pPlayerTransform->Get_State_Float4(CTransform::STATE_POSITION);

	// 각도에 따라 도착지점 계산
	_vector vDist = pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION) - XMLoadFloat4(&m_vPosition);

	_float rotatedX = vDist.m128_f32[0] * cos(m_fAngle) - vDist.m128_f32[2] * sin(m_fAngle);
	_float rotatedZ = vDist.m128_f32[0] * sin(m_fAngle) + vDist.m128_f32[2] * cos(m_fAngle);

	// 포물선 세팅을 위한 변수
	m_vStartPos = m_vPosition;

	if (true == m_isRandom)
	{
		_int iRandX = rand() % 4 - 2;
		_int iRandZ = rand() % 4 - 2;

		m_vEndPos.x = m_vPosition.x + rotatedX + iRandX;
		m_vEndPos.z = m_vPosition.z + rotatedZ + iRandZ;
	}
	else
	{
		m_vEndPos.x = m_vPosition.x + rotatedX;
		m_vEndPos.z = m_vPosition.z + rotatedZ;
	}
	m_vGoPos = m_vStartPos;

	// 포물선 함수
	Set_Parabola();

	// 트레일 풀링
	for (size_t i = 0; i < 10; i++)
	{
		CTrailRenderer::TRAIL_DESC TrailDesc = {};
		TrailDesc.fMaxLifeTime = 0.05f;
		TrailDesc.vScale = { 3.f, 0.5f, 1.f };
		TrailDesc.strComponentTag = TEXT("Prototype_Component_Texture_Bullet_Trail");

		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Trail"), TEXT("Prototype_GameObject_Effect_Trail"), &TrailDesc)))
			return E_FAIL;

		list<CGameObject*>* pList = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Trail"))->Get_List();

		if (nullptr != pList)
		{
			auto iter = pList->end();
			--iter;

			CTrailRenderer* pTrail = dynamic_cast<CTrailRenderer*>((*iter));
			m_vecTrail.emplace_back(pTrail);
			Safe_AddRef(pTrail);
		}
	}

	m_pGameInstance->StopSound(CSound::MONSTER_BULLET);
	if(FIRE_BULLET == m_iBulletType)
		m_pGameInstance->PlaySoundW(TEXT("BulletCreate2005001.wav"), CSound::MONSTER_BULLET, 1.f);
	else
		m_pGameInstance->PlaySoundW(TEXT("BulletCreate2003004.wav"), CSound::MONSTER_BULLET, 1.f);

	return S_OK;
}

_bool CBullet::Tick(_float fTimeDelta)
{
	if (m_isDead)
	{
		if (FIRE_BULLET == m_iBulletType)
		{
			CArea::AREA_DESC AreaDesc = {};
			AreaDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
			AreaDesc.vPosition.m128_f32[1] += m_fPosY;
			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Area"), TEXT("Prototype_GameObject_Fire_Area"), &AreaDesc)))
			{
				MSG_BOX(TEXT("Failed to Cloned : CParticle_Fire to CBullet"));
				return OBJ_NOEVENT;
			}

			CParticle_Fire::PARTICLE_FIRE_DESC ParticleFireDesc = {};
			ParticleFireDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
			ParticleFireDesc.iSelectNum = 0;
			ParticleFireDesc.fMaxFrame = 16.f;
			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Particle_Fire"), &ParticleFireDesc)))
			{
				MSG_BOX(TEXT("Failed to Cloned : CParticle_Fire to CBullet"));
				return OBJ_NOEVENT;
			}

			//ParticleFireDesc.iSelectNum = 1;
			//ParticleFireDesc.fMaxFrame = 17.f;
			//if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Particle_Fire"), &ParticleFireDesc)))
			//	return OBJ_NOEVENT;

			//ParticleFireDesc.iSelectNum = 2;
			//ParticleFireDesc.fMaxFrame = 12.f;
			//if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Particle_Fire"), &ParticleFireDesc)))
			//	return OBJ_NOEVENT;

			ParticleFireDesc.iSelectNum = 3;
			ParticleFireDesc.fMaxFrame = 12.f;
			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Particle_Fire"), &ParticleFireDesc)))	
			{
				MSG_BOX(TEXT("Failed to Cloned : CParticle_Fire to CBullet"));
				return OBJ_NOEVENT;
			}
		}

		CParticle_Red::PARTICLE_RED_DESC ParticleRed_Desc = {};
		ParticleRed_Desc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Particle_Red"), &ParticleRed_Desc)))
		{
			MSG_BOX(TEXT("Failed to Cloned : CParticle_Red to CBullet"));
			return OBJ_NOEVENT;
		}

		return OBJ_DEAD;
	}

	m_fLifeTime += fTimeDelta;

	if (NORMAL_BULLET == m_iBulletType)
	{
		m_fFrame = 0.f;

		if (0.2f < m_fLifeTime)
		{
			_vector vLook = XMVector3Normalize(m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION) - XMLoadFloat4(&m_vStartPos));
			_vector vPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION) - vLook * 1.2f;
			//vPos.m128_f32[1] -= m_fTrailY;
			//m_fTrailY += 0.001f;
			m_vecTrail[m_iCnt]->Set_Trail(vPos, vLook, _float3(1.f, 0.f, 0.f));
			++m_iCnt;
			if (10 <= m_iCnt)
			{
				m_iCnt = 0;
				//m_fTrailY = 0.f;
			}
		}

		//m_fLifeTime = 0.f;
	}
	else if (FIRE_BULLET == m_iBulletType)
	{
		m_fFrame += 30.f * fTimeDelta;

		if (m_fFrame >= 9.f)
			m_fFrame = 0.f;
	}

	//m_fLifeTime += fTimeDelta;
	m_fTime += fTimeDelta * m_fSpeed;
	JumpAttak();

	//m_pTransformCom->Go_Straight(fTimeDelta);

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CBullet::Late_Tick(_float fTimeDelta)
{
	SetUp_BillBoard();

	if(NORMAL_BULLET == m_iBulletType)
		m_pTransformCom->Set_Scaled(0.5f, 0.5f, 0.5f);
	else if(FIRE_BULLET == m_iBulletType)
		m_pTransformCom->Set_Scaled(1.f, 1.f, 1.f);

	if (NORMAL_BULLET == m_iBulletType)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), TEXT("Com_Collider")))))
		{
			// 사운드
			m_pGameInstance->StopSound(CSound::PLAYER_HIT);
			m_pGameInstance->PlaySoundW(TEXT("BodyHit4100001.wav"), CSound::PLAYER_HIT, 1.f);

			Set_Dead();

			CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
			if (nullptr != pPlayer)
				pPlayer->Set_HitCnt();
		}
	}
	
	if (LEVEL_STAGE10 != g_eLevel)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Box"), TEXT("Com_Collider")))))
			Set_Dead();
	}

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONLIGHT, this);

	CLayer* pLayer = m_pGameInstance->Get_Layer(LEVEL_STATIC, TEXT("Layer_Shield"));
	if (nullptr == pLayer)
		return;

	size_t iNumShield = pLayer->Get_ListSize();

	for (size_t i = 0; i < iNumShield; ++i)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Shield"), TEXT("Com_Collider"), (_uint)i))))
			m_isDead = true;
	}
}

HRESULT CBullet::Render()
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

	return S_OK;
}

HRESULT CBullet::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture_Diffuse */
	if (FAILED(__super::Add_Component(g_eLevel, m_strComponentTag,
		TEXT("Com_Texture_Diffuse"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_Sphere::BOUNDING_SPHERE_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.fRadius = 0.2f;

	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBullet::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", (_uint)m_fFrame);

	return S_OK;
}

void CBullet::Look_At()
{
	//CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_GAMEPLAY, TEXT("Layer_Monster"), g_strTransformTag));

	//_vector vLook = pMonsterTransform->Get_State_Vector(CTransform::STATE_LOOK);
	m_pTransformCom->Look_At_Angle(m_vLook, XMVectorSet(0.f, 1.f, 0.f, 0.f), m_fAngle);
}

void CBullet::SetUp_BillBoard()
{
	_matrix		ViewMatrix;

	m_pCameraTransformCom = dynamic_cast<const CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Camera"), g_strTransformTag));

	ViewMatrix = m_pCameraTransformCom->Get_WorldMatrix();


	m_pTransformCom->Set_State(CTransform::STATE_RIGHT, ViewMatrix.r[CTransform::STATE_RIGHT]);
	m_pTransformCom->Set_State(CTransform::STATE_UP, ViewMatrix.r[CTransform::STATE_UP]);
	//m_pTransformCom->Set_State(CTransform::STATE_LOOK, ViewMatrix.r[CTransform::STATE_LOOK]);
}

void CBullet::Set_Parabola()
{
	m_fEndHight = m_vEndPos.y - m_vStartPos.y; // 도착지점의 높이와 시작지점 높이의 차를 구해줌
	m_fHeight = m_fMaxHeight - m_vStartPos.y; // 

	m_fGravity = 2.f * m_fHeight / (m_fMaxTime * m_fMaxTime);

	m_fAxisY = sqrtf(2.f * m_fGravity * m_fHeight);

	_float b = -2.f * m_fAxisY;
	_float c = 2.f * m_fEndHight;

	m_fEndTime = (-b + sqrtf(b * b - 4.f * m_fGravity * c)) / (2.f * m_fGravity);

	m_fAxisX = -(m_vStartPos.x - m_vEndPos.x) / m_fEndTime;
	m_fAxisZ = -(m_vStartPos.z - m_vEndPos.z) / m_fEndTime;
}

void CBullet::JumpAttak()
{
	m_vGoPos.x = m_vStartPos.x + m_fAxisX * m_fTime;
	m_vGoPos.y = m_vStartPos.y + (m_fAxisY * m_fTime) - (0.5f * m_fGravity * m_fTime * m_fTime);
	m_vGoPos.z = m_vStartPos.z + m_fAxisZ * m_fTime;

	if (0.f < m_vGoPos.y)
	{
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vGoPos);
	}
	else
	{
		Set_Dead();
	}
}

CBullet* CBullet::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBullet* pInstance = new CBullet(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CBullet"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CBullet::Clone(void* pArg)
{
	CBullet* pInstance = new CBullet(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CBullet"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBullet::Free()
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
