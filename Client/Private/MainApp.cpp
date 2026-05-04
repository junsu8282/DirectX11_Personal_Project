#include "..\Public\MainApp.h"
#include "GameInstance.h"
#include "Level_Loading.h"
#include "Loading.h"

CMainApp::CMainApp()
	: m_pGameInstance(CGameInstance::Get_Instance())
{
	Safe_AddRef(m_pGameInstance);	

	//D3D11_SAMPLER_DESC

	/*m_pGraphic_Device->SetRenderState(D3DRS_TEXTUREFACTOR, 0x);*/
}


HRESULT CMainApp::Initialize()
{
	ENGINE_DESC		EngineDesc = {};

	EngineDesc.hWnd = g_hWnd;
	EngineDesc.isWindowed = true;
	EngineDesc.iWinSizeX = g_iWinSizeX;
	EngineDesc.iWinSizeY = g_iWinSizeY;

	/* 내 게임의 기초 초기화 과정을 거치자. */
	if (FAILED(m_pGameInstance->Initialize_Engine(g_hInst, LEVEL_END, EngineDesc, &m_pDevice, &m_pContext)))
		return E_FAIL;

	if (FAILED(Ready_Fonts()))
		return E_FAIL;

	if (FAILED(Ready_Prototype_Component_For_Static()))
		return E_FAIL;

	if (FAILED(Open_Level(LEVEL_LOGO)))
		return E_FAIL;

	
	return S_OK;
}

void CMainApp::Tick(_float fTimeDelta)
{
	m_pGameInstance->Tick_Engine(fTimeDelta);
}

HRESULT CMainApp::Render()
{
	if (nullptr == m_pGameInstance)
		return E_FAIL;

	m_pGameInstance->Begin_Draw(_float4(0.6588f, 0.8157f, 0.1216f, 1.f));

	m_pGameInstance->Draw();

	m_pGameInstance->End_Draw();

	return	S_OK;
}

HRESULT CMainApp::Ready_Fonts()
{
	// MakeSpriteFont "넥슨lv1고딕 Bold" /FontSize:30 /FastPack /CharacterRegion:0x0020-0x00FF /CharacterRegion:0x3131-0x3163 /CharacterRegion:0xAC00-0xD800 /DefaultCharacter:0xAC00 140.spritefont
	if (FAILED(m_pGameInstance->Add_Font(m_pDevice, m_pContext, TEXT("Font_Default"), TEXT("../Bin/Resources/Fonts/SansusBlu25.spritefont"))))
		return E_FAIL; // 25

	if (FAILED(m_pGameInstance->Add_Font(m_pDevice, m_pContext, TEXT("Font_Size12"), TEXT("../Bin/Resources/Fonts/SansusBlu12.spritefont"))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Font(m_pDevice, m_pContext, TEXT("Font_Size13"), TEXT("../Bin/Resources/Fonts/SansusBlu13.spritefont"))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Font(m_pDevice, m_pContext, TEXT("Font_Size15"), TEXT("../Bin/Resources/Fonts/SansusBlu15.spritefont"))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Font(m_pDevice, m_pContext, TEXT("Font_Size18"), TEXT("../Bin/Resources/Fonts/SansusBlu18.spritefont"))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Font(m_pDevice, m_pContext, TEXT("Font_Size20"), TEXT("../Bin/Resources/Fonts/SansusBlu20.spritefont"))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMainApp::Open_Level(LEVEL eLevelID)
{
	if (LEVEL_LOADING == eLevelID)
		return E_FAIL;

	m_pGameInstance->Open_Level(LEVEL_LOADING, CLevel_Loading::Create(m_pDevice, m_pContext, eLevelID));

	return	S_OK;
}

HRESULT CMainApp::Ready_Prototype_Component_For_Static()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* For.Prototype_Component_Texture_Lobby */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Loading"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Loading/Loading.png")))))
		return E_FAIL;

	/* For.Prototype_Component_VIBuffer_Rect */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		CVIBuffer_Rect::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* Prototype_Component_VIBuffer_Instance_Point */
	CVIBuffer_Instance::INSTANCE_DESC		InstanceDesc{};

	ZeroMemory(&InstanceDesc, sizeof InstanceDesc);
	InstanceDesc.vCenter = _float3(0.f, 0.f, 0.f);
	InstanceDesc.vPivot = InstanceDesc.vCenter;
	InstanceDesc.vRange = _float3(3.f, 0.f, 3.f);
	InstanceDesc.vMinScale = _float3(0.3f, 0.3f, 0.3f);
	InstanceDesc.vMaxScale = _float3(1.f, 1.f, 1.f);
	InstanceDesc.iNumInstance = 50;
	InstanceDesc.isLoop = false;
	InstanceDesc.vLifeTime = _float2(3.f, 5.0f);

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Instance_Point"),
		CVIBuffer_Instance_Point::Create(m_pDevice, m_pContext, InstanceDesc))))
		return E_FAIL;

	ZeroMemory(&InstanceDesc, sizeof InstanceDesc);
	InstanceDesc.vCenter = _float3(0.f, 0.f, 0.f);
	InstanceDesc.vPivot = InstanceDesc.vCenter;
	InstanceDesc.vRange = _float3(0.1f, 0.f, 0.1f);
	InstanceDesc.vMinScale = _float3(0.2f, 0.2f, 0.2f);
	InstanceDesc.vMaxScale = _float3(0.4f, 0.4f, 0.4f);
	InstanceDesc.iNumInstance = 10;
	InstanceDesc.vLifeTime = _float2(0.1f, 0.3f);
	InstanceDesc.isLoop = false;
	InstanceDesc.vSpeed = _float2(1.f, 5.f);

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Instance_Point_Spread"),
		CVIBuffer_Instance_Point::Create(m_pDevice, m_pContext, InstanceDesc))))
		return E_FAIL;

	/* Prototype_Component_Texture_Circle */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Circle"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Snow/Spark.png")))))
		return E_FAIL;

	/* For.Prototype_Component_VIBuffer_Terrain */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Terrain"),
		CVIBuffer_Terrain::Create(m_pDevice, m_pContext, 19, 34))))
		return E_FAIL;

	/*Prototype_Component_Texture_Mask*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Mask"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Terrain/Mask.dds"), 1))))
		return E_FAIL;

	/*Prototype_Component_Texture_Brush*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Brush"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Terrain/Brush.png"), 1))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Miscellaneous */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Miscellaneous"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Skill/UICommon_Title_Yellow.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_FootStep */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_FootStep"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Smoke/smoke_02.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Smoke */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Smoke"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Smoke/smoke01.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_LevelUI */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_LevelUI"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/LevelExp/BattleUI_Exp0.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_LevelExpUI */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_LevelExpUI"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/LevelExp/BattleUI_Exp1.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_LevelUp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_LevelUp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/LevelExp/jiantou.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_PlayerHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_PlayerHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/PlayerHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_PlayerHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_PlayerHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/PlayerHp/BattleUI_Blood_Player.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_SkillBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_SkillBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Skill/skbg.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_SkillButton */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_SkillButton"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Skill/levelupskill_bg.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Skill_HP */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Skill"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Skill/Skills%d.png"), 2))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_GameOverBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_GameOverBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Gameover/Gameoverbg.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_GameOverButton */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_GameOverButton"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Gameover/AdButton.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Obstacle_Water */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Obstacle_Water"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Obstacles/Water/water%d.png"), 47))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Obstacle_Splinter */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Obstacle_Splinter"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Obstacles/Splinter/Splinter.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Obstacle_Gear */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Obstacle_Gear"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Obstacles/Gear/gear%d.png"), 7))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Arrow_Trail */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Arrow_Trail"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Trail/eff_buff_28_Mask.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Bullet_Trail*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Bullet_Trail"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Trail/Bullet5001_trail.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Stone_Trail*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Stone_Trail"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Trail/3042_trail01.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Orbit_Trail*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Orbit_Trail"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Trail/arcanetrail.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Coin_Trail*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Coin_Trail"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Trail/cointrail.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Orbit*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Orbit"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Snow/Bullet1081.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_DoorOpen*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_DoorOpen"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/DoorOpen/eff_triangle_soft_02.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_DoorOpenMask*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_DoorOpenMask"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/DoorOpen/New_rocket_backpack_fire.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_ProjectileCollision*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_ProjectileCollision"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/BulletCollision/D_2D_Explode_%d.png"), 4))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Effect_Hit*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Effect_Hit"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Hit/baodian002.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Effect_AttackSpeed*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Effect_AttackSpeed"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/AttackSpeed/M_2D_IconAttackSpeed.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Effect_AttackSpeedBg*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Effect_AttackSpeedBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/AttackSpeed/M_2D_Light_01.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Advertisement */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Advertisement"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Advertisement/advertisement.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Effect_Dead */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Effect_Dead"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Dead/eff_dead_01.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Dust */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Dust"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Smoke/frost_cloud.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Player-------------------*/
	/* Prototype_Component_Model_Player 3039_01 (merge)*/
	_matrix		PlayerTransform = XMMatrixIdentity();
	PlayerTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Player"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Player/1001_01.fbx", PlayerTransform))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Weapon-------------------*/
	/* Prototype_Component_Model_Weapon_Bow*/
	_matrix		BowTransform = XMMatrixIdentity();
	BowTransform = XMMatrixScaling(0.75f, 0.75f, 0.75f) * XMMatrixTranslation(0.05f, 0.07f, 0.f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Weapon_Bow"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Weapon/Bow/WeaponHand8004.fbx", BowTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Arrow*/
	_matrix		ArrowTransform = XMMatrixIdentity();
	ArrowTransform = XMMatrixScaling(0.8f, 0.8f, 0.8f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Projectile_Arrow"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Weapon/Arrow/Arrow.fbx", ArrowTransform))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Object-------------------*/
	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/* Prototype_Component_Model_Coin */
	_matrix		CoinTransform = XMMatrixIdentity();
	CoinTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationX(XMConvertToRadians(45.0f)) * XMMatrixTranslation(0.f, 0.f, 0.f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Coin"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Coin/3002.fbx", CoinTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Freezing */
	_matrix		FreezingTransform = XMMatrixIdentity();
	//CoinTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Freezing"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Ice/3052_01.fbx", FreezingTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Shield */
	_matrix		ShieldTransform = XMMatrixIdentity();
	ShieldTransform = XMMatrixScaling(0.025f, 0.025f, 0.025f) * XMMatrixRotationY(XMConvertToRadians(180.0f)) * XMMatrixTranslation(0.f, 1.f, 2.f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Shield"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Shield/shield.fbx", ShieldTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_Small_Tree */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_Small_Tree"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Tree/Tree1/tree_1 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_Tree */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_Tree"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Tree/Tree2/tree_4 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_PineTree */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_PineTree"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Tree/Tree3/TreeNew8 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_PalmTree */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_PalmTree"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Tree/Tree4/treeNew (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_StripGrass */
	_matrix		GrassTransform = XMMatrixIdentity();
	//GrassTransform = XMMatrixScaling(0.08f, 2.f, 1.f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_StripGrass"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/strip_grass/strip_grass_1 (merge).fbx", GrassTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_TrainRoad */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_TrainRoad"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Train/train_road/strip_train.fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_CarRoad */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_CarRoad"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Car/road/strip_road_1 (3) (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_Bench */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_Bench"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Bench/Bench (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_Truck */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_Truck"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Car/Truck/truck_blue (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_Wagon */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_Wagon"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Car/Wagon/Wagon (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_PinkCar */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_PinkCar"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Car/Pink/car_pink (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_PurpleCar */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_PurpleCar"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Car/Purple/car_purple (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_Taxi */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_Taxi"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Car/Taxi/Taxi (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_TrainFront */
	_matrix		TrainTransform = XMMatrixIdentity();
	TrainTransform = XMMatrixRotationY(XMConvertToRadians(90.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_TrainFront"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Train/train_front/train_front (merge).fbx", TrainTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_TrainMiddle */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_TrainMiddle"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Train/train_middle/train_middle (merge).fbx", TrainTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_TrainBack */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_TrainBack"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Train/train_back/train_back (merge).fbx", TrainTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Object_Door */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Object_Door"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Object/Door/grave_door_01.fbx", TrainTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_NormalBox */
	_matrix		BoxTransform = XMMatrixIdentity();
	BoxTransform = XMMatrixScaling(0.005f, 0.005f, 0.005f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_NormalBox"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Box/Box.fbx", BoxTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_BrokeBox */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_BrokeBox"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Box/BrokenBox/BrokeBox.fbx", BoxTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_BrokenBox */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_BrokenBox"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Box/BrokenBox/BrokenBox.fbx", BoxTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_BrokenBox2 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_BrokenBox2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Box/BrokenBox/BrokenBox2.fbx", BoxTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_BrokenBox3 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_BrokenBox3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Box/BrokenBox/BrokenBox3.fbx", BoxTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_Wheel */
	_matrix		BasicTransform = XMMatrixIdentity();
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_Wheel"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Wheel/2007.fbx", BasicTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_Fence */
	_matrix		FenceTransform = XMMatrixIdentity();
	FenceTransform = XMMatrixScaling(0.015f, 0.015f, 0.015f) * XMMatrixRotationY(XMConvertToRadians(-90.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_Fence"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/woodfence/WoodFence1.fbx", FenceTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_Barrel */
	_matrix		BarrelTransform = XMMatrixIdentity();
	BarrelTransform = XMMatrixScaling(0.004f, 0.004f, 0.004f) * XMMatrixRotationY(XMConvertToRadians(27.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Obstacle_Barrel"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Barrel/barrel.fbx", BarrelTransform))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_UI-------------------*/
	/* Prototype_Component_Model_Target */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Model_Target"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/UI/Target/Target.fbx", BasicTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("콜라이더를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Collider_AABB"),
		CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_AABB))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Collider_OBB"),
		CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_OBB))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Collider_Sphere"),
		CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_SPHERE))))
		return E_FAIL;

	m_strLoadingText = TEXT("셰이더를(을) 로딩 중 입니다.");

	/* For.Prototype_Component_Shader_VtxPosTex */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxPosTex.hlsl"), VTXPOSTEX::Elements, VTXPOSTEX::iNumElements))))
		return E_FAIL;

	/* For.Prototype_Component_Shader_VtxNorTex */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxNorTex"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxNorTex.hlsl"), VTXNORTEX::Elements, VTXNORTEX::iNumElements))))
		return E_FAIL;

	/* For.Prototype_Component_Shader_VtxModel */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxModel.hlsl"), VTXMESH::Elements, VTXMESH::iNumElements))))
		return E_FAIL;

	/* For.Prototype_Component_Shader_VtxAnimModel */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxAnimModel"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxAnimModel.hlsl"), VTXANIMMESH::Elements, VTXANIMMESH::iNumElements))))
		return E_FAIL;

	/* For.Prototype_Component_Shader_VtxInstance_Rect */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxInstance_Rect"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxInstance_Rect.hlsl"), VTXINSTANCE_RECT::Elements, VTXINSTANCE_RECT::iNumElements))))
		return E_FAIL;

	/* For.Prototype_Component_Shader_VtxInstance_Point */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxInstance_Point"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxInstance_Point.hlsl"), VTXINSTANCE_POINT::Elements, VTXINSTANCE_POINT::iNumElements))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체의 원형을(를) 로딩 중 입니다.");
	/* For.Prototype_GameObject_Loading */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Loading"),
		CLoading::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	return	S_OK;
}

CMainApp * CMainApp::Create()
{
	CMainApp*		pInstance = new CMainApp();

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed To Created : CMainApp"));
		
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMainApp::Free()
{
	__super::Free();

	Safe_Release(m_pDevice);
	Safe_Release(m_pContext);

	Safe_Release(m_pGameInstance);

	CGameInstance::Release_Engine();
}
