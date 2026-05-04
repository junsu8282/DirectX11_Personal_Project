#include "..\Public\Camera_Free.h"

CCamera_Free::CCamera_Free(ID3D11Device * pDevice, ID3D11DeviceContext * pContext)
	: CCamera{ pDevice, pContext }
{

}

CCamera_Free::CCamera_Free(const CCamera_Free & rhs)
	: CCamera{ rhs }
{

}

HRESULT CCamera_Free::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCamera_Free::Initialize(void * pArg)
{
	if (nullptr == pArg)
		return E_FAIL;
	
	CAMERA_FREE_DESC*	pCameraFree = (CAMERA_FREE_DESC*)pArg;

	m_fMouseSensor = pCameraFree->fMouseSensor;
	

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

_bool CCamera_Free::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	//if (m_pGameInstance->Get_DIKeyState(DIK_V, CInput_Device::KEY_DOWN))
	//	m_isView = !m_isView;

	//if (false == m_isView)
	//{
		//if (m_pGameInstance->Get_DIKeyState(DIK_LSHIFT, CInput_Device::KEY_PRESSING))
		//{
		//	if (m_pGameInstance->Get_DIKeyState(DIK_A, CInput_Device::KEY_PRESSING))
		//	{
		//		m_pTransformCom->Go_Left(fTimeDelta);
		//	}
		//	if (m_pGameInstance->Get_DIKeyState(DIK_D, CInput_Device::KEY_PRESSING))
		//	{
		//		m_pTransformCom->Go_Right(fTimeDelta);
		//	}
		//	if (m_pGameInstance->Get_DIKeyState(DIK_W, CInput_Device::KEY_PRESSING))
		//	{
		//		m_pTransformCom->Go_Straight(fTimeDelta);
		//	}
		//	if (m_pGameInstance->Get_DIKeyState(DIK_S, CInput_Device::KEY_PRESSING))
		//	{
		//		m_pTransformCom->Go_Backward(fTimeDelta);
		//	}

		//	_long	MouseMove = { 0 };

		//	if (MouseMove = m_pGameInstance->Get_DIMouseMove(DIMMS_X))
		//	{
		//		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta * MouseMove * m_fMouseSensor);
		//	}
		//	if (MouseMove = m_pGameInstance->Get_DIMouseMove(DIMMS_Y))
		//	{
		//		m_pTransformCom->Turn(m_pTransformCom->Get_State_Vector(CTransform::STATE_RIGHT), fTimeDelta * MouseMove * m_fMouseSensor);
		//	}
		//}
	//}
	//else
	//{
	//}

	CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
	if (nullptr == pPlayerTransform)
		return OBJ_DEAD;

	_float3		vScaled = m_pTransformCom->Get_Scaled();

	_vector vPlayerPos = pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION);
	m_fX = XMVectorGetX(vPlayerPos);
	m_fZ = XMVectorGetZ(vPlayerPos);
	if (22.f < vPlayerPos.m128_f32[2])
	{
		m_fZ = 22.f;
		_vector vCameraPos = /*vPlayerPos +*/ XMVectorSet(m_fX, 31.f, m_fZ - 12.f, 1.f);
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vCameraPos);
	}
	else
	{
		_vector vCameraPos = /*vPlayerPos +*/ XMVectorSet(m_fX, 31.f, m_fZ - 12.f, 1.f);
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vCameraPos);
	}
	if (7.f > vPlayerPos.m128_f32[0])
	{
		m_fX = 7.f;
		_vector vCameraPos = /*vPlayerPos +*/ XMVectorSet(m_fX, 31.f, m_fZ - 12.f, 1.f);
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vCameraPos);
	}
	if (11.f < vPlayerPos.m128_f32[0])
	{
		m_fX = 11.f;
		_vector vCameraPos = /*vPlayerPos +*/ XMVectorSet(m_fX, 31.f, m_fZ - 12.f, 1.f);
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vCameraPos);
	}

	CameraShaking(fTimeDelta);

	__super::Bind_PipeLines();

	return OBJ_NOEVENT;
}

void CCamera_Free::Late_Tick(_float fTimeDelta)
{
}

HRESULT CCamera_Free::Render()
{
	return S_OK;
}

void CCamera_Free::CameraShaking(_float fTimeDelta)
{
	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

	if (m_fDuration > 0.f)
	{
		_float shakeOffsetX = (_float)(rand() % 100 - 50) * 0.01f * m_fIntensity;
		_float shakeOffsetY = (_float)(rand() % 100 - 50) * 0.01f * m_fIntensity;

		vPos.x += shakeOffsetX;
		vPos.z += shakeOffsetY;

		m_fDuration -= fTimeDelta;
	}
	else
		m_fIntensity = 0.f;

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
}

CCamera_Free * CCamera_Free::Create(ID3D11Device * pDevice, ID3D11DeviceContext * pContext)
{
	CCamera_Free*		pInstance = new CCamera_Free(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CCamera_Free"));

		Safe_Release(pInstance);
	}

	return pInstance;

}

CGameObject * CCamera_Free::Clone(void * pArg)
{
	CCamera_Free*		pInstance = new CCamera_Free(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Created : CCamera_Free"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCamera_Free::Free()
{
	__super::Free();

}
