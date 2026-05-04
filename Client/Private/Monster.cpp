#include "Monster.h"
#include "Layer.h"
#include "HitEffect.h"

CMonster::CMonster(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLandObject{ pDevice, pContext }
{
}

CMonster::CMonster(const CMonster& rhs)
	: CLandObject{ rhs }
{

}

HRESULT CMonster::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CMonster::Initialize(void* pArg)
{
	if (nullptr != pArg)
	{
		LANDOBJECT_DESC* pLandObject = (LANDOBJECT_DESC*)pArg;

		pLandObject->fSpeedPerSec = 10.f;
		pLandObject->fRotationPerSec = XMConvertToRadians(90.0f);
		m_vPosition = pLandObject->vPosition;
		m_fLeft = pLandObject->fLeft;
		m_fRight = pLandObject->fRight;
		m_fUp = pLandObject->fUp;
		m_fDown = pLandObject->fDown;
		m_iHitCnt = pLandObject->iHitCnt;
	}

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	m_iLandingEffectCnt = 20;	// Smoke ¿Ã∆Â∆Æ ∞≥ºˆ

	m_pTransformCom->Look_At(XMVectorSet(0.f, 0.f, -1.f, 1.f));
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);
	
	//CMonsterHpBar::MONSTERHP_DESC	MonsterHpDesc{};

	m_pMonsterHp = dynamic_cast<CMonsterHpBar*>(m_pGameInstance->Clone_GameObject(TEXT("Prototype_GameObject_MonsterHpBar")));
	if (nullptr == m_pMonsterHp)
		return E_FAIL;
	m_pMonsterHp->Set_MaxHp(m_iHitCnt);

	// ««∞› ¿Ã∆Â∆Æ «Æ∏µ
	for (size_t i = 0; i < 2; i++)
	{
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_HitEffect"), TEXT("Prototype_GameObject_Effect_Hit"))))
			return E_FAIL;

		list<CGameObject*>* pList = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_HitEffect"))->Get_List();

		if (nullptr != pList)
		{
			auto iter = pList->end();
			--iter;

			CHitEffect* pHitEffect = dynamic_cast<CHitEffect*>((*iter));
			m_vecHitEffect.emplace_back(pHitEffect);
			Safe_AddRef(pHitEffect);
		}
	}

	return S_OK;
}

_bool CMonster::Tick(_float fTimeDelta)
{
	if (LEVEL_STAGE10 != g_eLevel)
	{
		m_pMonsterHp->Set_Pos(m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION));
		m_pMonsterHp->Tick(fTimeDelta);
	}

	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	vPos.y = 1.f;
	m_vecHitEffect[m_iHitEffCnt]->Set_Pos(vPos);

	if (true == m_isHit)
	{
		m_vecHitEffect[m_iHitEffCnt]->Set_HitEffect(m_fEffectScale, fTimeDelta, m_fY);
		++m_iHitEffCnt;
		if (2 <= m_iHitEffCnt)
		{
			m_iHitEffCnt = 0;
		}

		m_isHit = false;
	}
	//if (m_isDead)
	//	return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void CMonster::Late_Tick(_float fTimeDelta)
{
	if (LEVEL_STAGE10 != g_eLevel)
		m_pMonsterHp->Late_Tick(fTimeDelta);

	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	if (m_fLeft > vPos.x)
	{
		vPos.x = m_fLeft;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}
	else if (m_fRight < vPos.x)
	{
		vPos.x = m_fRight;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}
	else if (m_fDown > vPos.z)
	{
		vPos.z = m_fDown;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}
	else if (m_fUp < vPos.z)
	{
		vPos.z = m_fUp;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}

	Sphere_Collision();
	AABB_Water_Collision();
	AABB_Box_Collision();
}

HRESULT CMonster::Render()
{
	//m_pMonsterHp->Render();

	return S_OK;
}

void CMonster::AABB_Collision()
{
}

void CMonster::AABB_Water_Collision()
{
	_float fX(0.f), fZ(0.f);

	CLayer* pMonsterLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pMonsterLayer)
		return;

	CLayer* pWaterLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Water"));
	if (nullptr == pWaterLayer)
		return;

	size_t iNumMonster = pMonsterLayer->Get_ListSize();
	size_t iNumWater = pWaterLayer->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; i++) 
	{
		for (size_t j = 0; j < iNumWater; j++)
		{
			CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), g_strTransformTag, (_uint)i));
			CTransform* pWaterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Water"), g_strTransformTag, (_uint)j));
			_float4 vWaterPos = pWaterTransform->Get_State_Float4(CTransform::STATE_POSITION);
			_float4 vMonsterPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

			if (Check_Rect(pWaterTransform, &fX, &fZ))
			{
				if (fX > fZ)
				{
					// ªÛ«œ
					if (vMonsterPos.z > vWaterPos.z)
					{
						vMonsterPos.z += fZ;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
					else
					{
						vMonsterPos.z += -fZ;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
				}
				else
				{
					// ¡¬øÏ
					if (vMonsterPos.x > pWaterTransform->Get_State_Float4(CTransform::STATE_POSITION).x - 0.5f)
					{
						vMonsterPos.x += fX;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
					else
					{
						vMonsterPos.x += -fX;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
				}
			}
		}
	}
}

void CMonster::AABB_Box_Collision()
{
	_float fX(0.f), fZ(0.f);

	CLayer* pMonsterLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pMonsterLayer)
		return;

	CLayer* pBoxLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"));
	if (nullptr == pBoxLayer)
		return;

	size_t iNumMonster = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"))->Get_ListSize();
	size_t iNumBox = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"))->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; i++)
	{
		for (size_t j = 0; j < iNumBox; j++)
		{
			CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), g_strTransformTag, (_uint)i));
			CTransform* pBoxTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Box"), g_strTransformTag, (_uint)j));
			_float4 vBoxPos = pBoxTransform->Get_State_Float4(CTransform::STATE_POSITION);
			_float4 vMonsterPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

			if (Check_Rect(pBoxTransform, &fX, &fZ))
			{
				if (fX > fZ)
				{
					// ªÛ«œ
					if (vMonsterPos.z > vBoxPos.z)
					{
						vMonsterPos.z += fZ;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
					else
					{
						vMonsterPos.z += -fZ;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
				}
				else
				{
					// ¡¬øÏ
					if (vMonsterPos.x > pBoxTransform->Get_State_Float4(CTransform::STATE_POSITION).x - 0.5f)
					{
						vMonsterPos.x += fX;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
					else
					{
						vMonsterPos.x += -fX;
						m_pTransformCom->Set_State(CTransform::STATE_POSITION, vMonsterPos);
					}
				}
			}
		}
	}
}

_bool CMonster::Check_Rect(CTransform* pTransform, _float* pX, _float* pZ)
{
	_float4 vMonsterPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);
	_float4 vWaterPos = pTransform->Get_State_Float4(CTransform::STATE_POSITION);

	_float3 fPlayerSize = m_pTransformCom->Get_Scaled();
	_float3 fMonsterSize = pTransform->Get_Scaled();

	_float fWidth = abs(vMonsterPos.x - vWaterPos.x);
	_float fHeight = abs(vMonsterPos.z - vWaterPos.z);

	_float fRadiusX = (fPlayerSize.x + fMonsterSize.x) * 0.5f;
	_float fRadiusZ = (fPlayerSize.z + fMonsterSize.z) * 0.5f;

	if ((fRadiusX >= fWidth) && (fRadiusZ >= fHeight))
	{
		*pX = (fRadiusX - fWidth) * 0.25f;
		*pZ = (fRadiusZ - fHeight) * 0.25f;

		return true;
	}
	return false;
}

void CMonster::Sphere_Collision()
{
	_float fDist = { 0.f };

	CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"));
	if (nullptr == pLayer)
		return;

	size_t iNumMonster = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Monster"))->Get_ListSize();

	for (size_t i = 0; i < iNumMonster; i++)
	{
		CTransform* pMonsterTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Monster"), g_strTransformTag, (_uint)i));

		if (m_pTransformCom == pMonsterTransform)
			continue;

		_vector vMonsterPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
		_vector vOtherMonsterPos = pMonsterTransform->Get_State_Vector(CTransform::STATE_POSITION);

		_float vMonsterSize = m_pTransformCom->Get_Scaled().x;
		_float vOtherMonsterSize = pMonsterTransform->Get_Scaled().x;

		if (Check_Sphere(pMonsterTransform, &fDist))
		{
			_float fOverlap = (vMonsterSize + vOtherMonsterSize) - fDist;

			_vector vDirection = XMVector3Normalize(XMVectorSetY(XMVectorSubtract(vOtherMonsterPos, vMonsterPos), 0.f));

			_vector vPushVector = XMVectorScale(vDirection, fOverlap);

			pMonsterTransform->Set_State(CTransform::STATE_POSITION, XMVectorSetW(XMVectorAdd(vMonsterPos, vPushVector), 1.f));
		}
	}
}

_bool CMonster::Check_Sphere(CTransform* pTransform, _float* fDist)
{
	_vector vPlayerPos = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);
	_vector vMonsterPos = pTransform->Get_State_Vector(CTransform::STATE_POSITION);

	_float fPlayerSize = m_pTransformCom->Get_Scaled().x;
	_float fMonsterSize = pTransform->Get_Scaled().x;

	*fDist = XMVectorGetX(XMVector3Length(XMVectorSubtract(vPlayerPos, vMonsterPos)));

	return *fDist < (fPlayerSize + fMonsterSize) * 0.5f;
}

void CMonster::Free()
{
	__super::Free();

	Safe_Release(m_pMonsterHp);

	for (auto iter : m_vecHitEffect)
		Safe_Release(iter);
	m_vecHitEffect.clear();
}
