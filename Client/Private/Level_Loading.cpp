#include "..\Public\Level_Loading.h"
#include "Loader.h"

#include "GameInstance.h"

#include "Level_Logo.h"
#include "Level_Lobby.h"
#include "Level_GamePlay.h"
#include "Level_Stage1.h"
#include "Level_Stage2.h"
#include "Level_Stage3.h"
#include "Level_Stage4.h"
#include "Level_Stage5.h"
#include "Level_Stage6.h"
#include "Level_Stage7.h"
#include "Level_Stage8.h"
#include "Level_Stage9.h"
#include "Level_Stage10.h"
#include "Loading.h"

CLevel_Loading::CLevel_Loading(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLevel{ pDevice, pContext }
{
}

HRESULT CLevel_Loading::Initialize(LEVEL eNextLevelID)
{
	if (FAILED(__super::Initialize()))
		return E_FAIL;

	m_eNextLevelID = eNextLevelID;

	/* 스레드를 생성하여 자원로드를 맡긴다. */
	m_pLoader = CLoader::Create(m_pDevice, m_pContext, eNextLevelID);
	if (nullptr == m_pLoader)
		return E_FAIL;	

	if (FAILED(Ready_Layer_BackGround()))
		return E_FAIL;

	return S_OK;
}



void CLevel_Loading::Tick(_float fTimeDelta)
{
	//if (nullptr == m_pLoader)
	//{
	//	MSG_BOX(TEXT("nullptr : m_pLoader"));
	//	return;
	//}
	//else if (nullptr == m_pGameInstance)
	//{
	//	MSG_BOX(TEXT("nullptr : m_pGameInstance"));
	//	return;
	//}

	__super::Tick(fTimeDelta);

	if (true == m_pLoader->isFinished())
	{
		CLevel* pLevel = { nullptr };

		switch (m_eNextLevelID)
		{
		case LEVEL_LOGO:
			pLevel = CLevel_Logo::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_LOBBY:
			pLevel = CLevel_Lobby::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_GAMEPLAY:
			pLevel = CLevel_GamePlay::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE1:
			pLevel = CLevel_Stage1::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE2:
			pLevel = CLevel_Stage2::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE3:
			pLevel = CLevel_Stage3::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE4:
			pLevel = CLevel_Stage4::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE5:
			pLevel = CLevel_Stage5::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE6:
			pLevel = CLevel_Stage6::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE7:
			pLevel = CLevel_Stage7::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE8:
			pLevel = CLevel_Stage8::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE9:
			pLevel = CLevel_Stage9::Create(m_pDevice, m_pContext);
			break;
		case LEVEL_STAGE10:
			pLevel = CLevel_Stage10::Create(m_pDevice, m_pContext);
			break;
		}

		if (nullptr == pLevel)
			return;

		if (FAILED(m_pGameInstance->Open_Level(m_eNextLevelID, pLevel)))
			return;
	}
}

HRESULT CLevel_Loading::Render()
{
	wsprintf(m_szFont, TEXT("세계 진입 중......"));

	if (FAILED(__super::Render()))
		return E_FAIL;

	// 글씨
	m_pGameInstance->Render_Font(TEXT("Font_Size13"), m_szFont, _float2(g_iWinSizeX * 0.5f - 59.f, 380.f), XMVectorSet(0.698f, 0.698f, 0.698f, 1.f), 0.f);

	m_pLoader->Output();

	return S_OK;
}

HRESULT CLevel_Loading::Ready_Layer_BackGround()
{
	CLoading::LOADING_DESC  Loading_desc = {};
	Loading_desc.pLoader = m_pLoader;

	if (FAILED(m_pGameInstance->Add_Clone(LEVEL_LOADING, TEXT("Layer_BackGround"), TEXT("Prototype_GameObject_Loading"), &Loading_desc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Loading::Ready_Layer_UI()
{
	return E_NOTIMPL;
}

CLevel_Loading * CLevel_Loading::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eNextLevelID)
{
	CLevel_Loading*		pInstance = new CLevel_Loading(pDevice, pContext);

	if (FAILED(pInstance->Initialize(eNextLevelID)))
	{
		MSG_BOX(TEXT("Failed To Created : CLevel_Loading"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_Loading::Free()
{
	__super::Free();

	Safe_Release(m_pLoader);
}
