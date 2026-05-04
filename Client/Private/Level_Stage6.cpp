#include "Level_Stage6.h"
#include "Level_Loading.h"
#include "Camera_Free.h"
#include "Player.h"
#include "Stone_Golem.h"
#include "TerrainMesh.h"
#include "Object.h"
#include "Box.h"
#include "Gear.h"
#include "Micro_Skeleton.h"

CLevel_Stage6::CLevel_Stage6(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CLevel{ pDevice, pContext }
{
}

HRESULT CLevel_Stage6::Initialize()
{
    if (FAILED(__super::Initialize()))
        return E_FAIL;

    if (FAILED(Ready_Lights()))
        return E_FAIL;

    if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
        return E_FAIL;


    if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
        return E_FAIL;

    if (FAILED(Ready_LandObject()))
        return E_FAIL;

    return S_OK;
}

void CLevel_Stage6::Tick(_float fTimeDelta)
{
    __super::Tick(fTimeDelta);

    CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
    if (nullptr == pPlayer)
    {
        MSG_BOX(TEXT("Failed To Get Object : CPlayer"));
        return;
    }

    if (pPlayer->Get_IsNextStage())
    {
        g_eLevel = LEVEL_STAGE7;
        if (FAILED(m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL_STAGE7))))
            return;
    }

    else if (m_pGameInstance->Get_DIKeyState(DIK_RETURN, CInput_Device::KEY_DOWN))
    {
        g_eLevel = LEVEL_STAGE7;
        if (FAILED(m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL_STAGE7))))
            return;
    }
}

HRESULT CLevel_Stage6::Render()
{
    if (FAILED(__super::Render()))
        return E_FAIL;

    SetWindowText(g_hWnd, TEXT("Stage6"));

    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Lights()
{
    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Layer_Camera(const wstring& strLayerTag)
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

    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, strLayerTag, TEXT("Prototype_GameObject_Camera_Free"), &CameraDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Layer_BackGround(const wstring& strLayerTag)
{
    Load_StageMap();
    Load_Box();
    Load_Gear();

    CLandObject::LANDOBJECT_DESC LandObject_Desc = {};
    LandObject_Desc.fSpeedPerSec = 6.f;
    LandObject_Desc.fRotationPerSec = 90.f;
    LandObject_Desc.isDir = false;
    LandObject_Desc.vPosition = _float4(WALL_LEFT, 0.f, 23.5f, 1.f);
    LandObject_Desc.vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    LandObject_Desc.vPosition = _float4(WALL_RIGHT, 0.f, 20.5f, 1.f);
    LandObject_Desc.vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    LandObject_Desc.vPosition = _float4(WALL_LEFT, 0.f, 17.5f, 1.f);
    LandObject_Desc.vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    LandObject_Desc.vPosition = _float4(WALL_RIGHT, 0.f, 14.5f, 1.f);
    LandObject_Desc.vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    LandObject_Desc.vPosition = _float4(WALL_LEFT, 0.f, 11.5f, 1.f);
    LandObject_Desc.vLook = XMVectorSet(0.f, 0.f, 1.f, 0.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    // 상
    LandObject_Desc.vPosition = _float4(6.5f, 0.f, WALL_UP, 1.f);
    LandObject_Desc.vLook = XMVectorSet(-1.f, 0.f, 0.f, 0.f);
    LandObject_Desc.isDir = true;
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    LandObject_Desc.vPosition = _float4(11.5f, 0.f, WALL_UP, 1.f);
    LandObject_Desc.vLook = XMVectorSet(-1.f, 0.f, 0.f, 0.f);
    LandObject_Desc.isDir = true;
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    LandObject_Desc.vPosition = _float4(4.5f, 0.f, WALL_DOWN + 8.f, 1.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    LandObject_Desc.vPosition = _float4(13.5f, 0.f, WALL_DOWN + 8.f, 1.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Wheel"), TEXT("Prototype_GameObject_Obstacle_Wheel"), &LandObject_Desc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CLevel_Stage6::Ready_LandObject()
{
    /* 구한정보들을 각 랜드오브젝트르 생성할 때 던진다. */
    if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
        return E_FAIL;

    if (FAILED(Ready_Layer_Player(TEXT("Layer_Player"))))
        return E_FAIL;

    if (FAILED(Ready_Layer_TerrainMesh(TEXT("Layer_TerrainMesh"))))
        return E_FAIL;

    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Layer_Player(const wstring& strLayerTag)
{
    CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
    if (nullptr == pPlayer)
        return E_FAIL;

    dynamic_cast<CTransform*>(pPlayer->Get_Component(g_strTransformTag))->Set_State(CTransform::STATE_POSITION, _float4(9.f, 0.f, 8.f, 1.f));
    pPlayer->Set_WallCollison(WALL_LEFT, WALL_RIGHT, WALL_UP, WALL_DOWN + 8.f);

    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Layer_Monster(const wstring& strLayerTag)
{
    CLandObject::LANDOBJECT_DESC		LandObjectDesc = {};
    LandObjectDesc.vPosition = _float4(5.5f, 0.f, 21.5f, 1.f);
    LandObjectDesc.fLeft = WALL_LEFT;
    LandObjectDesc.fRight = WALL_RIGHT;
    LandObjectDesc.fUp = WALL_UP;
    LandObjectDesc.fDown = WALL_DOWN + 8.f;
    LandObjectDesc.iHitCnt = 10;

    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, strLayerTag, TEXT("Prototype_GameObject_Monster_Treant"), &LandObjectDesc)))
        return E_FAIL;

    LandObjectDesc.vPosition = _float4(12.5f, 0.f, 21.5f, 1.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, strLayerTag, TEXT("Prototype_GameObject_Monster_Treant"), &LandObjectDesc)))
        return E_FAIL;

    CMicro_Skeleton::MICRO_SKELETON_DESC MicroSkeletonDesc = {};
    MicroSkeletonDesc.vPosition = _float4(5.5f, 0.f, 16.f, 1.f);
    MicroSkeletonDesc.fLeft = WALL_LEFT;
    MicroSkeletonDesc.fRight = WALL_RIGHT;
    MicroSkeletonDesc.fUp = WALL_UP;
    MicroSkeletonDesc.fDown = WALL_DOWN + 8.f;
    MicroSkeletonDesc.isRealDead = false;
    MicroSkeletonDesc.iHitCnt = 10;

    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, strLayerTag, TEXT("Prototype_GameObject_Monster_Micro_Skeleton"), &MicroSkeletonDesc)))
        return E_FAIL;

    MicroSkeletonDesc.vPosition = _float4(12.5f, 0.f, 16.f, 1.f);
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, strLayerTag, TEXT("Prototype_GameObject_Monster_Micro_Skeleton"), &MicroSkeletonDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Layer_Effect(const wstring& strLayerTag)
{
    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Layer_TerrainMesh(const wstring& strLayerTag)
{
    if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, strLayerTag, TEXT("Prototype_GameObject_TerrainMesh"))))
        return E_FAIL;

    return S_OK;
}

HRESULT CLevel_Stage6::Ready_Layer_Object(const wstring& strLayerTag)
{
    return S_OK;
}

void CLevel_Stage6::Load_StageMap()
{
    HANDLE		hFile = CreateFile(L"../Data/Object2.dat", GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (INVALID_HANDLE_VALUE == hFile)
        return;

    DWORD	dwByte(0);

    _uint iObjectNum = { 0 };
    CObject::OBJECT_DESC ObjectDesc = {};
    ReadFile(hFile, &iObjectNum, sizeof(_uint), &dwByte, nullptr);

    for (_uint i = 0; iObjectNum > i; ++i)
    {
        _tchar strComponentTag[MAX_PATH] = L"";
        _uint iStrlen = { 0 };

        ReadFile(hFile, &ObjectDesc.WorldMatrix, sizeof(_matrix), &dwByte, nullptr);
        ReadFile(hFile, &iStrlen, sizeof(_uint), &dwByte, nullptr);
        ReadFile(hFile, &strComponentTag[0], sizeof(_tchar) * iStrlen, &dwByte, nullptr);
        wstring strTag(&strComponentTag[0], &strComponentTag[iStrlen]);

        if (!strTag.compare(L"Prototype_Component_Model_Object_StripGrass"))
            ReadFile(hFile, &ObjectDesc.iGrassCnt, sizeof(_uint), &dwByte, nullptr);

        ObjectDesc.strComponentTag = strTag;

        if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Object"), TEXT("Prototype_GameObject_Object"), &ObjectDesc)))
        {
            MSG_BOX(TEXT("Failed To Cloned : CObject to Data"));
            return;
        }
    }

    CloseHandle(hFile);
}

void CLevel_Stage6::Load_Box()
{
    HANDLE		hFile = CreateFile(L"../Data/Box6.dat", GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (INVALID_HANDLE_VALUE == hFile)
        return;

    DWORD	dwByte(0);

    _uint iObjectNum = { 0 };
    CBox::BOX_DESC BoxDesc = {};
    ReadFile(hFile, &iObjectNum, sizeof(_uint), &dwByte, nullptr);

    for (_uint i = 0; iObjectNum > i; ++i)
    {
        _tchar strComponentTag[MAX_PATH] = L"";
        _uint iStrlen = { 0 };

        ReadFile(hFile, &BoxDesc.WorldMatrix, sizeof(_matrix), &dwByte, nullptr);
        ReadFile(hFile, &iStrlen, sizeof(_uint), &dwByte, nullptr);
        ReadFile(hFile, &strComponentTag[0], sizeof(_tchar) * iStrlen, &dwByte, nullptr);
        wstring strTag(&strComponentTag[0], &strComponentTag[iStrlen]);

        BoxDesc.strComponentTag = strTag;

        if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Box"), TEXT("Prototype_GameObject_Obstacle_Box"), &BoxDesc)))
        {
            MSG_BOX(TEXT("Failed To Cloned : CBox to Data"));
            return;
        }
    }

    CloseHandle(hFile);
}

void CLevel_Stage6::Load_Gear()
{
    HANDLE		hFile = CreateFile(L"../Data/Gear6.dat", GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (INVALID_HANDLE_VALUE == hFile)
        return;

    DWORD	dwByte(0);

    _uint iGearNum = { 0 };
    CGear::GEAR_DESC GearDesc = {};
    ReadFile(hFile, &iGearNum, sizeof(_uint), &dwByte, nullptr);

    for (_uint i = 0; iGearNum > i; ++i)
    {
        ReadFile(hFile, &GearDesc.WorldMatrix, sizeof(_matrix), &dwByte, nullptr);
        ReadFile(hFile, &GearDesc.iTextureIndex, sizeof(_uint), &dwByte, nullptr);

        if (FAILED(m_pGameInstance->Add_Clone(LEVEL_STAGE6, TEXT("Layer_Gear"), TEXT("Prototype_GameObject_Obstacle_Gear"), &GearDesc)))
        {
            MSG_BOX(TEXT("Failed To Cloned : CGear to Data"));
            return;
        }
    }

    CloseHandle(hFile);
}

CLevel_Stage6* CLevel_Stage6::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    CLevel_Stage6* pInstance = new CLevel_Stage6(pDevice, pContext);

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX(TEXT("Failed To Created : CLevel_Stage6"));

        Safe_Release(pInstance);
    }

    return pInstance;
}

void CLevel_Stage6::Free()
{
    __super::Free();
}
