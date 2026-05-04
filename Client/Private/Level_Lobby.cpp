#include "Level_Lobby.h"

#include "GameInstance.h"
#include "Level_Loading.h"
#include "Button.h"

CLevel_Lobby::CLevel_Lobby(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLevel{ pDevice, pContext }
{
}

HRESULT CLevel_Lobby::Initialize()
{
	m_pGameInstance->PlayBGM(L"uibg.wav");
	//m_pGameInstance->BGMVolumeDown(0.46f);

	if (FAILED(__super::Initialize()))
		return E_FAIL;

	if (FAILED(Ready_Layer_Lobby(TEXT("Layer_Lobby"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_UI()))
		return E_FAIL;

	return S_OK;
}

void CLevel_Lobby::Tick(_float fTimeDelta)
{
	__super::Tick(fTimeDelta);

	//if (m_pGameInstance->Get_DIKeyState(DIK_RETURN, CInput_Device::KEY_DOWN))
	//{
	//	m_pGameInstance->StopSound(CSound::BGM);

	//	if (FAILED(m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL_GAMEPLAY))))
	//		return;
	//}

	CButton* pButton = dynamic_cast<CButton*>(m_pGameInstance->Get_Object(LEVEL_LOBBY, TEXT("Layer_Button")));
	if (nullptr == pButton)
		return;

	if (true == pButton->Get_IsNextStage())
	{
		g_eLevel = LEVEL_GAMEPLAY;
		if (FAILED(m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL_GAMEPLAY))))
			return;
	}
}

HRESULT CLevel_Lobby::Render()
{
	wsprintf(m_szStage, TEXT("1.신록의 대초원"));


	if (FAILED(__super::Render()))
		return E_FAIL;

	// 그림자
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 104.f, 123.5f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 105.f, 123.5f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 106.f, 123.5f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
	// 테두리
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 104.f, 119.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 106.f, 119.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 104.f, 121.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 106.f, 121.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
	// 글씨
	m_pGameInstance->Render_Font(TEXT("Font_Default"), m_szStage, _float2(g_iWinSizeX * 0.5f - 105.f, 120.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);

	SetWindowText(g_hWnd, TEXT("로비레벨입니다."));



	return S_OK;
}

HRESULT CLevel_Lobby::Ready_Layer_Lobby(const wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_LOBBY, strLayerTag, TEXT("Prototype_GameObject_Lobby"))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Lobby::Ready_Layer_UI()
{
	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_LOBBY, TEXT("Layer_Button"), TEXT("Prototype_GameObject_Button"))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_LOBBY, TEXT("Layer_Lobby"), TEXT("Prototype_GameObject_ChapterUI"))))
		return E_FAIL;

	return S_OK;
}

CLevel_Lobby* CLevel_Lobby::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CLevel_Lobby* pInstance = new CLevel_Lobby(pDevice, pContext);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed To Created : CLevel_Lobby"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_Lobby::Free()
{
	__super::Free();

	m_pGameInstance->StopSound(CSound::BGM);
}
