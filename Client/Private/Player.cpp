#include "Player.h"

#include "Body_Player.h"
#include "Weapon.h"
#include "Monster.h"
#include "Target.h"
#include "Box.h"
#include "Shield.h"
#include "FootStep.h"
#include "LandingEffect.h"
#include "Orbit.h"
#include "DoorOpen.h"
#include "Camera_Free.h"

CPlayer::CPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLandObject{ pDevice, pContext }
{
}

CPlayer::CPlayer(const CPlayer& rhs)
	: CLandObject{ rhs }
{

}

HRESULT CPlayer::Initialize_Prototype()
{

	return S_OK;
}

HRESULT CPlayer::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 5.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (nullptr != pArg)
	{
		LANDOBJECT_DESC* pLandObject = (LANDOBJECT_DESC*)pArg;

		pLandObject->fSpeedPerSec = 5.f;
		pLandObject->fRotationPerSec = XMConvertToRadians(90.0f);
		m_vPosition = pLandObject->vPosition;
		m_fLeft = pLandObject->fLeft;
		m_fRight = pLandObject->fRight;
		m_fUp = pLandObject->fUp;
		m_fDown = pLandObject->fDown;
	}
	
	m_iLandingEffectCnt = 20;
	m_iHitCnt = 20;

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	if (FAILED(Add_PartObjects()))
		return E_FAIL;

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);

	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Target"), TEXT("Prototype_GameObject_Target"))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_LevelUI"), TEXT("Prototype_GameObject_LevelUI"))))
		return E_FAIL;

	//COrbit::ORBIT_DESC OrbitDesc = {};
	//OrbitDesc.fAngle = 0.f;
	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Orbit"), TEXT("Prototype_GameObject_Orbit"), &OrbitDesc)))
	//	return E_FAIL;

	//OrbitDesc.fAngle = 180.f;
	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Orbit"), TEXT("Prototype_GameObject_Orbit"), &OrbitDesc)))
	//	return E_FAIL;

	m_pTargetTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Target"), g_strTransformTag));
	Safe_AddRef(m_pTargetTransform);

	// 풋스텝 풀링
	for (size_t i = 0; i < 3; i++)
	{
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_FootStep"), TEXT("Prototype_GameObject_Effect_FootStep"))))
			return E_FAIL;

		list<CGameObject*>* pList = m_pGameInstance->Get_Layer(LEVEL_STATIC, TEXT("Layer_FootStep"))->Get_List();

		if (nullptr != pList)
		{
			auto iter = pList->end();
			--iter;

			CFootStep* pFootStep = dynamic_cast<CFootStep*>((*iter));
			m_vecFootStep.emplace_back(pFootStep);
			Safe_AddRef(pFootStep);
		}
	}

	m_pPlayerHpBar = dynamic_cast<CPlayerHpBar*>(m_pGameInstance->Clone_GameObject(TEXT("Prototype_GameObject_PlayerHpBar")));

	return S_OK;
}

_bool CPlayer::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	if (true == m_isHit)
	{
		m_fHitTime += fTimeDelta;
		if (0.2f > m_fHitTime)
			m_iPass = 3;
		else
		{
			m_fHitTime = 0.f;
			m_isHit = false;
		}
	}
	else
		m_iPass = 0;

	if (0 >= m_iHitCnt)
		m_isDeath = true;

	m_pPlayerHpBar->Set_Pos(m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION));
	m_pPlayerHpBar->Tick(fTimeDelta);

	m_fLifeTime += fTimeDelta;

	if (LEVEL_GAMEPLAY == g_eLevel)
	{
		_float4 vPosHeight = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

		if (0.1f < vPosHeight.y)
		{
			vPosHeight.y -= 0.4f;
			m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosHeight);
		}
		else
		{
			vPosHeight.y = 0.f;
			m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPosHeight);

			if (false == m_isLanding)
			{
				CLandingEffect::LANDINGEFFECT_DESC LandingEffectDesc = {};

				LandingEffectDesc.vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
				LandingEffectDesc.fDistance = 0.25f;
				LandingEffectDesc.vColor = XMVectorSet(1.f, 0.9608f, 0.8078f, 1.f);
				LandingEffectDesc.strComponentTag = TEXT("Prototype_Component_Texture_FootStep");
				_float fMagicNumberY = 0.001f;
				for (size_t i = 0; i < m_iLandingEffectCnt; ++i)
				{
					LandingEffectDesc.vPosition.m128_f32[1] += (_float)i * fMagicNumberY;
					LandingEffectDesc.fAngle = (_float)i * 360.f / (_float)m_iLandingEffectCnt;
					if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Landing"), TEXT("Prototype_GameObject_Effect_Landing"), &LandingEffectDesc)))
					{
						MSG_BOX(TEXT("Failed to Cloned : CLandingEffect to CPlayer"));
						return OBJ_NOEVENT;
					}
				}

				// 카메라 셰이킹
				CCamera_Free* pCamera = dynamic_cast<CCamera_Free*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Camera")));
				if (nullptr == pCamera)
				{
					MSG_BOX(TEXT("Failed to Get_Object : CCamera_Free to CPlayer"));
					return OBJ_NOEVENT;
				}

				pCamera->Set_Shake(0.15f, 0.2f);

				m_pGameInstance->PlaySoundW(TEXT("HeroDropDown.wav"), CSound::EFFECT, 1.f);
				m_isLanding = true;
				m_isStartSkill = true;
			}
			else
			{
				if (true == m_isStartSkill)
				{
					m_fSkillSelectTime += fTimeDelta;
					if (1.f < m_fSkillSelectTime)
					{
						if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_BackGround"), TEXT("Prototype_GameObject_SkillBg"))))
						{
							MSG_BOX(TEXT("Failed To Cloned : CSkillBg to CPlayer"));
							return OBJ_NOEVENT;
						}
						Set_NonKeyInput(true);

						m_isStartSkill = false;
					}
				}
			}
		}
	}

	// 플레이어 상태처리
	if (true != m_isNonKeyInput)
		Change_State();

	// 가장 가까운 몬스터를 향해 바라본다
	Target_Monster();

	Set_Skill();

	// 플레이어 마우스 피킹 무빙
	m_fStepTimeDelta += fTimeDelta;
	if (true == m_isMove)
	{
		m_isMove = !m_pTransformCom->Move_toTarget(XMLoadFloat3(&m_vTargetPos), fTimeDelta, 0.5f);
		if (0.15f < m_fStepTimeDelta)
		{
			m_pGameInstance->PlaySoundW(TEXT("footstep07.wav"), CSound::PLAYER, 1.f);
			m_fStepTimeDelta = 0.f;
		}
	}

	if (LEVEL_STAGE10 == g_eLevel)
	{
		if (true == Get_IsNextStage())
		{
			if (false == m_isEnd)
			{
				if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE10, TEXT("Layer_End"), TEXT("Prototype_GameObject_End"))))
					return E_FAIL;

				m_isEnd = true;
			}
		}
	}

	for (auto& Pair : m_PartObjects)
		Pair.second->Tick(fTimeDelta);

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CPlayer::Late_Tick(_float fTimeDelta)
{
	m_pPlayerHpBar->Late_Tick(fTimeDelta);

	for (auto& Pair : m_PartObjects)
		Pair.second->Late_Tick(fTimeDelta);

	if (m_pBodyPlayer->Get_IsShoot())
	{
		m_pWeapon->Shot_Arrow();
		m_pBodyPlayer->Set_IsShoot();
	}

	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

	CDoorOpen* pDoorOpen = dynamic_cast<CDoorOpen*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Effect")));
	if (nullptr == pDoorOpen)
		return;

	if (m_fUp + 1.f < vPos.z)
		m_isNextStage = true;

	if (m_fLeft > vPos.x)
	{
		m_isNextStage = false;
		pDoorOpen->Set_Render(false);

		vPos.x = m_fLeft;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}
	if (m_fRight < vPos.x)
	{
		m_isNextStage = false;
		pDoorOpen->Set_Render(false);

		vPos.x = m_fRight;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}
	if (m_fDown > vPos.z)
	{
		m_isNextStage = false;
		pDoorOpen->Set_Render(false);

		vPos.z = m_fDown;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}

	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));

	if ((nullptr == pLayer || 0 == (_uint)pLayer->Get_ListSize()) && false == pDoorOpen->Get_Render())
	{
		pDoorOpen->Set_Render(true, false);
	}

	if (nullptr == pLayer || 0 == (_uint)pLayer->Get_ListSize())
	{
		if (8.5f > vPos.x && m_fUp < vPos.z)
		{
			if (m_fUp < vPos.z)
			{
				vPos.z = m_fUp;
				m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
			}
		}
		else if (9.5f < vPos.x && m_fUp < vPos.z)
		{
			if (m_fUp < vPos.z)
			{
				vPos.z = m_fUp;
				m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
			}
		}
	}
	else
	{
		if (m_fUp < vPos.z)
		{
			m_isNextStage = false;
			pDoorOpen->Set_Render(false, false);

			vPos.z = m_fUp;
			m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
		}
	}

	//AABB_Collision();
	Sphere_Collision();

	AABB_Water_Collision();
	AABB_Box_Collision();

	if (true == m_isCollision)
	{
		m_fCollisionTimeDelta += fTimeDelta;
		if (2.f < m_fCollisionTimeDelta)
		{
			m_isCollision = false;
			m_fCollisionTimeDelta = 0.f;
		}
	}

	Splinter_Collision();
	Wheel_Collision();

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
}

HRESULT CPlayer::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif

	return S_OK;
}

HRESULT CPlayer::Add_Components()
{
	/* Com_Collider */
	CBounding_AABB::BOUNDING_AABB_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.vSize = _float3(0.8f, 2.f, 0.8f);
	ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vSize.y * 0.5f, 0.f);


	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CPlayer::Add_PartObjects()
{
	/* For.Part_Body */
	CPartObject* pBodyObject = { nullptr };
	CBody_Player::BODY_DESC	BodyDesc{};

	BodyDesc.pParentMatrix = m_pTransformCom->Get_WorldFloat4x4_Ptr();
	BodyDesc.pState = &m_eState;
	BodyDesc.pPass = &m_iPass;

	pBodyObject = dynamic_cast<CPartObject*>(m_pGameInstance->Clone_GameObject(TEXT("Prototype_GameObject_Part_Body_Player"), &BodyDesc));
	if (nullptr == pBodyObject)
		return E_FAIL;

	m_pBodyPlayer = dynamic_cast<CBody_Player*>(pBodyObject);

	Safe_AddRef(m_pBodyPlayer);

	m_PartObjects.emplace(TEXT("Part_Body"), pBodyObject);

	/* For.Part_Weapon */
	CPartObject* pWeaponObject = { nullptr };
	CWeapon::WEAPON_DESC	WeaponDesc{};

	CModel* pModel = (CModel*)pBodyObject->Get_Component(TEXT("Com_Model"));

	WeaponDesc.pParentMatrix = m_pTransformCom->Get_WorldFloat4x4_Ptr();
	WeaponDesc.pSocket = pModel->Get_BonePtr("Bip001 L Hand");
	WeaponDesc.pState = &m_eState;
	WeaponDesc.fLeft = &m_fLeft;
	WeaponDesc.fRight = &m_fRight;
	WeaponDesc.fUp = &m_fUp;
	WeaponDesc.fDown = &m_fDown;

	pWeaponObject = dynamic_cast<CPartObject*>(m_pGameInstance->Clone_GameObject(TEXT("Prototype_GameObject_Part_Weapon_Bow"), &WeaponDesc));
	if (nullptr == pWeaponObject)
		return E_FAIL;

	m_pWeapon = dynamic_cast<CWeapon*>(pWeaponObject);

	Safe_AddRef(m_pWeapon);

	m_PartObjects.emplace(TEXT("Part_Weapon"), pWeaponObject);


	return S_OK;
}

_float3 CPlayer::Compute_MovePos()
{
	CVIBuffer_Terrain* pTerrainBuffer = dynamic_cast<CVIBuffer_Terrain*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_BackGround"), TEXT("Com_VIBuffer")));
	if (nullptr == pTerrainBuffer)
		return _float3(0.f, 0.f, 0.f);

	CTransform* pTerrainTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_BackGround"), g_strTransformTag));
	if (nullptr == pTerrainTransform)
		return _float3(0.f, 0.f, 0.f);

	return pTerrainBuffer->Compute_Picking(pTerrainTransform);
}

void CPlayer::Change_State()
{
	if (m_pGameInstance->Get_DIMouseState(DIMKS_LBUTTON, CInput_Device::KEY_PRESSING))
	{
		m_isMove = true;
		if (false == m_isNonKeyInput)
			m_vTargetPos = Compute_MovePos();
		else
			m_isMove = false;

		m_eState |= STATE_RUN;

		_float fFootStepTime = { 0.3f };
		if (fFootStepTime < m_fLifeTime)
		{
			_vector vPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
			vPos.m128_f32[1] = 0.01f;
			m_vecFootStep[m_iCnt]->Set_FootStep(vPos, m_fLifeTime);
			++m_iCnt;
			if (3 <= m_iCnt)
			{
				m_iCnt = 0;
			}

			m_fLifeTime = 0.f;
		}

		if (m_eState & STATE_IDLE)
			m_eState ^= STATE_IDLE;
		if (m_eState & STATE_PRE_ATT)
			m_eState ^= STATE_PRE_ATT;

	}
	else if (true == m_isAuto)
	{
		m_isAuto = false;
		m_isAttack = false;
		m_eState |= STATE_PRE_ATT;
		m_eState |= STATE_END_ATT;

		if (m_eState & STATE_IDLE)
			m_eState ^= STATE_IDLE;
		if (m_eState & STATE_RUN)
			m_eState ^= STATE_RUN;
	}
	else
	{
		m_isMove = false;
		if (m_eState & STATE_RUN)
		{
			m_eState ^= STATE_RUN;
			m_eState |= STATE_IDLE;
			m_isAttack = true;
		}

		if (m_eState & STATE_RUN)
			m_eState ^= STATE_RUN;
		if (m_eState & STATE_PRE_ATT)
			m_eState ^= STATE_PRE_ATT;
	}
}

void CPlayer::Target_Monster()
{
	_float shortestDistance = FLT_MAX;
	_bool bFindMonster = { false };
	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pLayer)
		return;

	size_t iNumMonster = pLayer->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; i++)
	{
		CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), g_strTransformTag, (_uint)i));
		if (nullptr != pMonsterTransform)
		{
			m_pMonsterPos = pMonsterTransform->Get_State_Vector(CTransform::STATE_POSITION);
			_vector vPlayerPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);

			_vector vDistance = XMVectorSubtract(m_pMonsterPos, vPlayerPos);

			_float fDistance = XMVectorGetX(XMVector3Length(vDistance));

			// 가장 짧은 거리 업데이트
			if (fDistance < shortestDistance)
			{
				if(nullptr != pMonsterTransform)
					m_pTargetTransform->Set_State(CTransform::STATE_POSITION, m_pMonsterPos);

				shortestDistance = fDistance;
				m_ShortestMonsterPos = m_pMonsterPos;
				bFindMonster = true;
			}
		}
	}

	// 가장 가까운 몬스터를 찾았다면, 플레이어가 그 몬스터를 바라보도록 함
	if (bFindMonster)
	{
		m_pTransformCom->Look_At(XMVectorSetY(m_ShortestMonsterPos, 0.f));

		if (true == m_isAttack)
			m_isAuto = true;
	}
	else
	{
		m_isAttack = true;
		m_isAuto = false;
		m_pTargetTransform->Set_State(CTransform::STATE_POSITION, XMVectorSet(5.f, -1.f, 1.f, 1.f));
	}
}

void CPlayer::Set_Skill()
{
	if (true == Get_IsSkillAct(SK_SHIELD))
	{
		CShield::SHIELD_DESC ShieldDesc = {};
		ShieldDesc.vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f);
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Shield"), TEXT("Prototype_GameObject_Shield"), &ShieldDesc)))
			return;

		ShieldDesc.vLook = XMVectorSet(0.f, 0.f, -1.f, 0.f);
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Shield"), TEXT("Prototype_GameObject_Shield"), &ShieldDesc)))
			return;

		Set_IsSkillAct(SK_SHIELD, false);
	}

	if (true == Get_IsSkillAct(SK_ORBIT))
	{
		COrbit::ORBIT_DESC OrbitDesc = {};
		OrbitDesc.fAngle = 0.f;
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Orbit"), TEXT("Prototype_GameObject_Orbit"), &OrbitDesc)))
			return;

		OrbitDesc.fAngle = 180.f;
		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, TEXT("Layer_Orbit"), TEXT("Prototype_GameObject_Orbit"), &OrbitDesc)))
			return;

		Set_IsSkillAct(SK_ORBIT, false);
	}
}

void CPlayer::Splinter_Collision()
{
	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Splinter"));
	if (nullptr == pLayer)
		return;

	size_t iNumSplinter = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Splinter"))->Get_ListSize();

	for(size_t i = 0; i < iNumSplinter; i++)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Splinter"), TEXT("Com_Collider"), (_uint)i))))
		{
			if (false == m_isCollision)
			{
				m_isCollision = true;

				// 사운드
				m_pGameInstance->StopSound(CSound::PLAYER_HIT);
				m_pGameInstance->PlaySoundW(TEXT("BodyHit4100001.wav"), CSound::PLAYER_HIT, 1.f);

				Set_HitCnt();
			}
		}
	}
}

void CPlayer::Wheel_Collision()
{
	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Wheel"));
	if (nullptr == pLayer)
		return;

	size_t iNumWheel = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Wheel"))->Get_ListSize();

	for (size_t i = 0; i < iNumWheel; i++)
	{
		if (true == m_pColliderCom->Intersect(dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Wheel"), TEXT("Com_Collider"), (_uint)i))))
		{
			if (false == m_isCollision)
			{
				m_isCollision = true;

				// 사운드
				m_pGameInstance->StopSound(CSound::PLAYER_HIT);
				m_pGameInstance->PlaySoundW(TEXT("BodyHit4100001.wav"), CSound::PLAYER_HIT, 1.f);

				Set_HitCnt();
			}
		}
	}
}

void CPlayer::AABB_Monster_Collision()
{
	_float fX(0.f), fZ(0.f);

	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pLayer)
		return;

	size_t iNumMonster = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"))->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; i++)
	{
		CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), g_strTransformTag, (_uint)i));
		_float4 vMonsterPos = pMonsterTransform->Get_State_Float4(CTransform::STATE_POSITION);

		if (Check_Rect(pMonsterTransform, &fX, &fZ))
		{
			if (fX > fZ)
			{
				// 상하
				if (m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).z < vMonsterPos.z)
				{
					vMonsterPos.z += fZ;
					pMonsterTransform->Set_State(CTransform::STATE_POSITION, vMonsterPos);
				}
				else
				{
					vMonsterPos.z += -fZ;
					pMonsterTransform->Set_State(CTransform::STATE_POSITION, vMonsterPos);
				}
			}
			else
			{
				// 좌우
				if (m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).x < pMonsterTransform->Get_State_Float4(CTransform::STATE_POSITION).x - 0.5f)
				{
					vMonsterPos.x += fX;
					pMonsterTransform->Set_State(CTransform::STATE_POSITION, vMonsterPos);
				}
				else
				{
					vMonsterPos.x += -fX;
					pMonsterTransform->Set_State(CTransform::STATE_POSITION, vMonsterPos);
				}
			}
		}
	}
}

void CPlayer::AABB_Water_Collision()
{
	_float fX(0.f), fZ(0.f);

	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Water"));
	if (nullptr == pLayer)
		return;

	size_t iNumWater = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Water"))->Get_ListSize();

	for (size_t i = 0; i < iNumWater; i++)
	{
		CTransform* pWaterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Water"), g_strTransformTag, (_uint)i));
		_float4 vWaterPos = pWaterTransform->Get_State_Float4(CTransform::STATE_POSITION);
		_float4 vPlayerPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

		if (Check_Rect(pWaterTransform, &fX, &fZ))
		{
			if (fX > fZ)
			{
				// 상하
				if (m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).z > vWaterPos.z)
				{
					vPlayerPos.z += fZ;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
				else
				{
					vPlayerPos.z += -fZ;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
			}
			else
			{
				// 좌우
				if (m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).x > pWaterTransform->Get_State_Float4(CTransform::STATE_POSITION).x - 0.5f)
				{
					vPlayerPos.x += fX;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
				else
				{
					vPlayerPos.x += -fX;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
			}
		}
	}
}

void CPlayer::AABB_Box_Collision()
{
	_float fX(0.f), fZ(0.f);

	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"));
	if (nullptr == pLayer)
		return;

	size_t iNumBox = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"))->Get_ListSize();

	for (size_t i = 0; i < iNumBox; i++)
	{
		CTransform* pBoxTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Box"), g_strTransformTag, (_uint)i));
		_float4 vBoxPos = pBoxTransform->Get_State_Float4(CTransform::STATE_POSITION);
		_float4 vPlayerPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

		if (Check_Rect_Box(pBoxTransform, &fX, &fZ))
		{
			if (fX > fZ)
			{
				// 상하
				if (m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).z > vBoxPos.z)
				{
					vPlayerPos.z += fZ;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
				else
				{
					vPlayerPos.z += -fZ;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
			}
			else
			{
				// 좌우
				if (m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION).x > pBoxTransform->Get_State_Float4(CTransform::STATE_POSITION).x - 0.5f)
				{
					vPlayerPos.x += fX;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
				else
				{
					vPlayerPos.x += -fX;
					m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPlayerPos);
				}
			}
		}
	}
}

_bool CPlayer::Check_Rect(CTransform* pTransform, _float* pX, _float* pZ)
{
	_float4 vPlayerPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	_float4 vCollisionPos = pTransform->Get_State_Float4(CTransform::STATE_POSITION);

	_float3 fPlayerSize = m_pTransformCom->Get_Scaled();
	_float3 fCollisionSize = pTransform->Get_Scaled();

	_float fWidth = abs(vPlayerPos.x - vCollisionPos.x);
	_float fHeight = abs(vPlayerPos.z - vCollisionPos.z);

	_float fRadiusX = (fPlayerSize.x + fCollisionSize.x) * 0.5f;
	_float fRadiusZ = (fPlayerSize.z + fCollisionSize.z) * 0.5f;

	if ((fRadiusX >= fWidth) && (fRadiusZ >= fHeight))
	{
		*pX = (fRadiusX - fWidth) * 0.25f;
		*pZ = (fRadiusZ - fHeight) * 0.25f;

		return true;
	}
	return false;
}

_bool CPlayer::Check_Rect_Box(CTransform* pTransform, _float* pX, _float* pZ)
{
	_float4 vPlayerPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	_float4 vMonsterPos = pTransform->Get_State_Float4(CTransform::STATE_POSITION);
	_float3 fMonsterSize = {};

	_float3 fPlayerSize = m_pTransformCom->Get_Scaled();
	_float2 fBoxSize = {};
	if (LEVEL_STAGE9 == g_eLevel)
		fBoxSize = dynamic_cast<CBox*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Box")))->Get_Size();
	else
		fMonsterSize = pTransform->Get_Scaled();

	_float fWidth = abs(vPlayerPos.x - vMonsterPos.x);
	_float fHeight = abs(vPlayerPos.z - vMonsterPos.z);

	_float fRadiusX = { 0.f };
	_float fRadiusZ = { 0.f };
	if (LEVEL_STAGE9 == g_eLevel)
	{
		fRadiusX = (fPlayerSize.x + fBoxSize.x) * 0.5f;
		fRadiusZ = (fPlayerSize.z + fBoxSize.y) * 0.5f;
	}
	else
	{
		fRadiusX = (fPlayerSize.x + fMonsterSize.x) * 0.5f;
		fRadiusZ = (fPlayerSize.z + fMonsterSize.z) * 0.5f;
	}


	if ((fRadiusX >= fWidth) && (fRadiusZ >= fHeight))
	{
		*pX = (fRadiusX - fWidth) * 0.25f;
		*pZ = (fRadiusZ - fHeight) * 0.25f;

		return true;
	}
	return false;
}

void CPlayer::Sphere_Collision()
{
	_float fDist = { 0.f };
	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pLayer)
		return;

	size_t iNumMonster = pLayer->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; i++)
	{
		CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), g_strTransformTag, (_uint)i));
		if (nullptr == pMonsterTransform)
			continue;

		_vector vPlayerPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
		_vector vMonsterPos = pMonsterTransform->Get_State_Vector(CTransform::STATE_POSITION);

		_float fPlayerSize = m_pTransformCom->Get_Scaled().x;
		_float fMonsterSize = pMonsterTransform->Get_Scaled().x;

		if (Check_Sphere(pMonsterTransform, &fDist))
		{
			if (LEVEL_STAGE10 != g_eLevel)
			{
				_float fOverlap = (fPlayerSize + fMonsterSize) - fDist;

				_vector vDirection = XMVector3Normalize(XMVectorSetY(XMVectorSubtract(vMonsterPos, vPlayerPos), 0.f));

				_vector vPushVector = XMVectorScale(vDirection, fOverlap);

				pMonsterTransform->Set_State(CTransform::STATE_POSITION, XMVectorSetW(XMVectorAdd(vPlayerPos, vPushVector), 1.f));
			}

			if (false == m_isCollision)
			{
				m_isCollision = true;

				// 사운드
				m_pGameInstance->StopSound(CSound::PLAYER_HIT);
				m_pGameInstance->PlaySoundW(TEXT("BodyHit4100001.wav"), CSound::PLAYER_HIT, 1.f);

				Set_HitCnt();
			}
		}
	}
}

_bool CPlayer::Check_Sphere(CTransform* pTransform, _float* fDist)
{
	_vector vPlayerPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
	_vector vMonsterPos = pTransform->Get_State_Vector(CTransform::STATE_POSITION);

	_float fPlayerSize = m_pTransformCom->Get_Scaled().x;
	_float fMonsterSize = pTransform->Get_Scaled().x;

	*fDist = XMVectorGetX(XMVector3Length(XMVectorSubtract(vPlayerPos, vMonsterPos)));

	return *fDist < (fPlayerSize + fMonsterSize) * 0.5f;
}

CPlayer* CPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CPlayer* pInstance = new CPlayer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CPlayer"));

		Safe_Release(pInstance);
	}

	return pInstance;

}

CGameObject* CPlayer::Clone(void* pArg)
{
	CPlayer* pInstance = new CPlayer(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Created : CPlayer"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPlayer::Free()
{
	__super::Free();

	for (auto& Pair : m_PartObjects)
		Safe_Release(Pair.second);

	Safe_Release(m_pBodyPlayer);
	Safe_Release(m_pWeapon);
	m_PartObjects.clear();

	Safe_Release(m_pColliderCom);
	Safe_Release(m_pTargetTransform);
	Safe_Release(m_pPlayerHpBar);

	for (auto iter : m_vecFootStep)
		Safe_Release(iter);
	m_vecFootStep.clear();
}
