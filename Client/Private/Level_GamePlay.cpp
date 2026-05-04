#include "Level_Loading.h"
#include "Level_GamePlay.h"
#include "Camera_Free.h"
#include "Object.h"
#include "Micro_Skeleton.h"
#include "Player.h"

CLevel_GamePlay::CLevel_GamePlay(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLevel{ pDevice, pContext }
{

}

HRESULT CLevel_GamePlay::Initialize()
{
	m_pGameInstance->PlayBGM(L"BGM_Wilderness.wav");
	m_pGameInstance->BGMVolumeDown(0.2f);
	if (FAILED(__super::Initialize()))
		return E_FAIL;

	if (FAILED(Ready_Lights()))
		return E_FAIL;

	if(FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;


	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
		return E_FAIL;

	if (FAILED(Ready_LandObject()))
		return E_FAIL;
	
	if (FAILED(Ready_Layer_Effect(TEXT("Layer_Effect"))))
		return E_FAIL;


	return S_OK;
}

void CLevel_GamePlay::Tick(_float fTimeDelta)
{
	__super::Tick(fTimeDelta);

	CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
	if (nullptr == pPlayer)
	{
		MSG_BOX(TEXT("Failed To Get Layer : CPlayer"));
		return;
	}

	if (pPlayer->Get_IsNextStage())
	{
		g_eLevel = LEVEL_STAGE1;
		if (FAILED(m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL_STAGE1))))
			return;
	}

	else if (m_pGameInstance->Get_DIKeyState(DIK_RETURN, CInput_Device::KEY_DOWN))
	{
		g_eLevel = LEVEL_STAGE1;
		if (FAILED(m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL_STAGE1))))
			return;
	}
	//if (GetAsyncKeyState('T') & 0x0001)
	//{
	//	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_Particle_Red"))))
	//		return;
	//}
}

HRESULT CLevel_GamePlay::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	SetWindowText(g_hWnd, TEXT("게임플레이레벨입니다."));

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Lights()
{
	LIGHT_DESC			LightDesc{};

	LightDesc.eType = LIGHT_DESC::TYPE_DIRECTIONAL;
	LightDesc.vDirection = _float4(0.f, -1.f, 1.f, 0.f);

	LightDesc.vDiffuse = _float4(1.f, 1.f, 1.f, 1.f);
	LightDesc.vAmbient = _float4(1.f, 1.f, 1.f, 1.f);
	LightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);

	if (FAILED(m_pGameInstance->Add_Light(LightDesc)))
		return E_FAIL;

	//LightDesc.eType = LIGHT_DESC::TYPE_POINT;
	//LightDesc.vPosition = _float4(9.f, 0.f, 20.f, 1.f);
	//LightDesc.fRange = 10.f;

	//LightDesc.vDiffuse = _float4(1.f, 1.f, 0.f, 1.f);
	//LightDesc.vAmbient = _float4(0.4f, 0.4f, 0.f, 1.f); 
	//LightDesc.vSpecular = _float4(1.f, 1.f, 0.4f, 1.f);
	//if (FAILED(m_pGameInstance->Add_Light(LightDesc)))
	//	return E_FAIL;

	//LightDesc.eType = LIGHT_DESC::TYPE_POINT;
	//LightDesc.vPosition = _float4(9.f, 0.f, 22.f, 1.f);
	//LightDesc.fRange = 10.f;

	//LightDesc.vDiffuse = _float4(0.f, 1.f, 0.f, 1.f);
	//LightDesc.vAmbient = _float4(0.2f, 0.4f, 0.2f, 1.f);
	//LightDesc.vSpecular = _float4(0.4f, 1.f, 0.4f, 1.f);
	//if (FAILED(m_pGameInstance->Add_Light(LightDesc)))
	//	return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Camera(const wstring & strLayerTag)
{
	CCamera_Free::CAMERA_FREE_DESC		CameraDesc{};

	CameraDesc.fMouseSensor = 0.1f;
	CameraDesc.fFovy = XMConvertToRadians(40.0f);
	CameraDesc.fAspect = (_float)g_iWinSizeX / g_iWinSizeY;
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 1000.0f;
	CameraDesc.vEye = _float4(0.f, 10.f, -4.f, 1.f);
	CameraDesc.vAt = _float4(0.f, 0.f, 0.f, 1.f);
	CameraDesc.fSpeedPerSec = 10.f;
	CameraDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, strLayerTag, TEXT("Prototype_GameObject_Camera_Free"), &CameraDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_LandObject()
{
	///* 랜드오브젝트용 객체들에게 필요한 데이터를 구한다.*/
	//CLandObject::LANDOBJECT_DESC		LandObjectDesc = {};
	//LandObjectDesc.pTerrainTransform = (CTransform*)(m_pGameInstance->Get_Component(LEVEL_GAMEPLAY, TEXT("Layer_BackGround"), g_strTransformTag));
	//LandObjectDesc.pTerrainVIBuffer = (CVIBuffer_Terrain*)(m_pGameInstance->Get_Component(LEVEL_GAMEPLAY, TEXT("Layer_BackGround"), TEXT("Com_VIBuffer")));	

	/* 구한정보들을 각 랜드오브젝트르 생성할 때 던진다. */
	if (FAILED(Ready_Layer_Player(TEXT("Layer_Player"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Effect(TEXT("Layer_Effect"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_TerrainMesh(TEXT("Layer_TerrainMesh"))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Player(const wstring & strLayerTag/*, CLandObject::LANDOBJECT_DESC& LandObjectDesc*/)
{
	CLandObject::LANDOBJECT_DESC		LandObjectDesc = {};
	LandObjectDesc.vPosition = _float4(9.f, 10.f, 11.f, 1.f);
	LandObjectDesc.fLeft = WALL_LEFT;
	LandObjectDesc.fRight = WALL_RIGHT;
	LandObjectDesc.fUp = WALL_UP;
	LandObjectDesc.fDown = WALL_DOWN;

	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, strLayerTag, TEXT("Prototype_GameObject_Player"), &LandObjectDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Monster(const wstring & strLayerTag)
{
	CLandObject::LANDOBJECT_DESC		LandObjectDesc = {};
	LandObjectDesc.vPosition = _float4(8.f, 0.f, 15.f, 1.f);
	LandObjectDesc.fLeft = WALL_LEFT;
	LandObjectDesc.fRight = WALL_RIGHT;
	LandObjectDesc.fUp = WALL_UP;
	LandObjectDesc.fDown = WALL_DOWN;

	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, TEXT("Layer_Monster"), TEXT("Prototype_GameObject_Monster_Ghost"), &LandObjectDesc)))
	//	return E_FAIL;
	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, TEXT("Layer_Monster"), TEXT("Prototype_GameObject_Monster_Tentacle"), &LandObjectDesc)))
	//	return E_FAIL;

	//LandObjectDesc.vPosition = _float4(10.f, 0.f, 15.f, 1.f);
	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, strLayerTag, TEXT("Prototype_GameObject_Monster_Bat"), &LandObjectDesc)))
	//	return E_FAIL;

	//LandObjectDesc.vPosition = _float4(11.f, 0.f, 10.f, 1.f);
	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, strLayerTag, TEXT("Prototype_GameObject_Monster_Plant"), &LandObjectDesc)))
	//	return E_FAIL;

	//LandObjectDesc.vPosition = _float4(10.f, 0.f, 15.f, 1.f);
	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, strLayerTag, TEXT("Prototype_GameObject_Monster_Treant"), &LandObjectDesc)))
	//	return E_FAIL;

	//CMicro_Skeleton::MICRO_SKELETON_DESC MicroSkeletonDesc = {};
	//MicroSkeletonDesc.vPosition = _float4(7.f, 0.f, 15.f, 1.f);
	//MicroSkeletonDesc.fLeft = WALL_LEFT;
	//MicroSkeletonDesc.fRight = WALL_RIGHT;
	//MicroSkeletonDesc.fUp = WALL_UP;
	//MicroSkeletonDesc.fDown = WALL_DOWN;
	//MicroSkeletonDesc.isRealDead = false;
	//if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, strLayerTag, TEXT("Prototype_GameObject_Monster_Micro_Skeleton"), &MicroSkeletonDesc)))
	//	return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Effect(const wstring & strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, strLayerTag, TEXT("Prototype_GameObject_Effect_DoorOpen"))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_TerrainMesh(const wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, strLayerTag, TEXT("Prototype_GameObject_TerrainMesh"))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_BackGround(const wstring & strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STATIC, strLayerTag, TEXT("Prototype_GameObject_Terrain"))))
		return E_FAIL;

	Load_StartingMap();
	/*
	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, strLayerTag, TEXT("Prototype_GameObject_Sky"))))
		return E_FAIL;
*/
	return S_OK;
}

void CLevel_GamePlay::Load_StartingMap()
{
	HANDLE		hFile = CreateFile(L"../Data/Object.dat", GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if (INVALID_HANDLE_VALUE == hFile)
		return;

	DWORD	dwByte(0);
	_bool isResult = { false };

	_uint iObjectNum = { 0 };
	CObject::OBJECT_DESC ObjectDesc = {};
	isResult = ReadFile(hFile, &iObjectNum, sizeof(_uint), &dwByte, nullptr);

	for (_uint i = 0; iObjectNum > i; ++i)
	{
		_tchar strComponentTag[MAX_PATH] = L"";
		_uint iStrlen = { 0 };

		isResult = ReadFile(hFile, &ObjectDesc.WorldMatrix, sizeof(_matrix), &dwByte, nullptr);
		isResult = ReadFile(hFile, &iStrlen, sizeof(_uint), &dwByte, nullptr);
		isResult = ReadFile(hFile, &strComponentTag[0], sizeof(_tchar) * iStrlen, &dwByte, nullptr);
		wstring strTag(&strComponentTag[0], &strComponentTag[iStrlen]);

		if (!strTag.compare(L"Prototype_Component_Model_Object_StripGrass"))
			isResult = ReadFile(hFile, &ObjectDesc.iGrassCnt, sizeof(_uint), &dwByte, nullptr);

		ObjectDesc.strComponentTag = strTag;

		if (FAILED(m_pGameInstance->Add_Clone(LEVEL_GAMEPLAY, TEXT("Layer_Object"), TEXT("Prototype_GameObject_Object"), &ObjectDesc)))
		{
			MSG_BOX(TEXT("Failed To Cloned : CObject to Data"));
			return;
		}
	}

	CloseHandle(hFile);
}

CLevel_GamePlay * CLevel_GamePlay::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CLevel_GamePlay*		pInstance = new CLevel_GamePlay(pDevice, pContext);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed To Created : CLevel_GamePlay"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_GamePlay::Free()
{
	__super::Free();
}
