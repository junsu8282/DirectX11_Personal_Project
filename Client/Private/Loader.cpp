#include "..\Public\Loader.h"
#include <process.h>
#include "GameInstance.h"
#include "Camera_Free.h"
#include "BackGround.h"
#include "Lobby.h"
#include "Terrain.h"
#include "TerrainMesh.h"
#include "Stone_Golem.h"
#include "Bat.h"
#include "Plant.h"
#include "Treant.h"
#include "Micro_Skeleton.h"
#include "Ghost.h"
#include "Tentacle.h"
#include "TentacleAttack.h"
#include "Stone.h"
#include "Seed.h"
#include "Bullet.h"
#include "Object.h"
#include "Box.h"
#include "Water.h"
#include "Splinter.h"
#include "Gear.h"
#include "Wheel.h"
#include "Body_Player.h"
#include "Weapon.h"
#include "Player.h"
#include "Arrow.h"
#include "Button.h"
#include "ChapterUI.h"
#include "Target.h"
#include "LevelUI.h"
#include "LevelUp.h"
#include "AngelNPC.h"
#include "SkillBg.h"
#include "SkillButton.h"
#include "AngelButton.h"
#include "Skill.h"
#include "AngelSkill.h"
#include "Miscellaneous.h"
#include "GameOverBg.h"
#include "GameOverButton.h"
#include "Shield.h"
#include "Area.h"
#include "RedCircle.h"
#include "Particle_Red.h"
#include "Particle_Fire.h"
#include "TrailRenderer.h"
#include "FootStep.h"
#include "LandingEffect.h"
#include "Orbit.h"
#include "MonsterHpBar.h"
#include "PlayerHpBar.h"
#include "BossHpBar.h"
#include "DoorOpen.h"
#include "ProjectileCollision.h"
#include "Coin.h"
#include "HitEffect.h"
#include "Freezing.h"
#include "AttackSpeed.h"
#include "AttackSpeedBg.h"
#include "DamageFont.h"
#include "Advertisement.h"
#include "DeadEffect.h"
#include "End.h"
//#include "Effect.h"
//#include "Sky.h"

CLoader::CLoader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice { pDevice }
	, m_pContext { pContext }
	, m_pGameInstance{ CGameInstance::Get_Instance() }
{
	Safe_AddRef(m_pGameInstance);
	Safe_AddRef(m_pDevice);
	Safe_AddRef(m_pContext);
}

_uint APIENTRY LoadingMain(void* pArg)
{
	CoInitializeEx(nullptr, COINIT_MULTITHREADED);

	/* 로더에게 지정된 레벨을 준비해라*/
	CLoader*		pLoader = (CLoader*)pArg;

	if (FAILED(pLoader->Start()))
		return 1;

	CoUninitialize();

	return 0;
}

HRESULT CLoader::Initialize(LEVEL eNextLevelID)
{
	m_eNextLevelID = eNextLevelID;

	InitializeCriticalSection(&m_Critical_Section);

	/* 스레드를 생성하낟. */
	m_hThread = (HANDLE)_beginthreadex(nullptr, 0, LoadingMain, this, 0, nullptr);
	if (0 == m_hThread)
		return E_FAIL;

	return S_OK;
}

HRESULT CLoader::Start()
{
	EnterCriticalSection(&m_Critical_Section);

	HRESULT		hr = { 0 };

	switch (m_eNextLevelID)
	{
	case Client::LEVEL_STATIC:
		break;
	case Client::LEVEL_LOADING:
		break;
	case Client::LEVEL_LOGO:
		hr = Loading_For_Logo();
		break;
	case Client::LEVEL_LOBBY:
		hr = Loading_For_Lobby();
		break;
	case Client::LEVEL_GAMEPLAY:
		hr = Loading_For_GamePlay();
		break;
	case Client::LEVEL_STAGE1:
		hr = Loading_For_Stage1();
		break;
	case Client::LEVEL_STAGE2:
		hr = Loading_For_Stage2();
		break;
	case Client::LEVEL_STAGE3:
		hr = Loading_For_Stage3();
		break;
	case Client::LEVEL_STAGE4:
		hr = Loading_For_Stage4();
		break;
	case Client::LEVEL_STAGE5:
		hr = Loading_For_Stage5();
		break;
	case Client::LEVEL_STAGE6:
		hr = Loading_For_Stage6();
		break;
	case Client::LEVEL_STAGE7:
		hr = Loading_For_Stage7();
		break;
	case Client::LEVEL_STAGE8:
		hr = Loading_For_Stage8();
		break;
	case Client::LEVEL_STAGE9:
		hr = Loading_For_Stage9();
		break;
	case Client::LEVEL_STAGE10:
		hr = Loading_For_Stage10();
		break;
	case Client::LEVEL_END:
		break;
	}

	if (FAILED(hr))
		return E_FAIL;

	LeaveCriticalSection(&m_Critical_Section);

	return S_OK;
}

HRESULT CLoader::Loading_For_Logo()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* For.Prototype_Component_Texture_Logo */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_LOGO, TEXT("Prototype_Component_Texture_Logo"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Logo/home_bg_normal.png")))))
		return E_FAIL;

	
	m_strLoadingText = TEXT("모델를(을) 로딩 중 입니다.");
	
	m_strLoadingText = TEXT("셰이더를(을) 로딩 중 입니다.");
	
	m_strLoadingText = TEXT("객체의 원형를(을) 로딩 중 입니다.");

	/* For.Prototype_GameObject_BackGround */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_BackGround"),
		CBackGround::Create(m_pDevice, m_pContext))))
		return E_FAIL;
	
	
	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Lobby()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* For.Prototype_Component_Texture_Lobby */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_LOBBY, TEXT("Prototype_Component_Texture_Lobby"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Lobby/home_bg_normal.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_Button */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_LOBBY, TEXT("Prototype_Component_Texture_Button"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/MainLobby/Button/ButtonSmall_Yellow.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_ChaterUI */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_LOBBY, TEXT("Prototype_Component_Texture_ChapterUI"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/MainLobby/MainUI_Chapter01.png")))))
		return E_FAIL;

	/* For.Prototype_Component_Texture_BottomUI */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_LOBBY, TEXT("Prototype_Component_Texture_BottomUI"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/MainLobby/bottomUI.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("객체의 원형를(을) 로딩 중 입니다.");

	/* For.Prototype_GameObject_Lobby */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Lobby"),
		CLobby::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Button */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Button"),
		CButton::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_ChapterUI */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_ChapterUI"),
		CChapterUI::Create(m_pDevice, m_pContext))))
		return E_FAIL;


	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_GamePlay()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* Prototype_Component_Texture_Terrain */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Terrain"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Terrain/Tile0.jpg")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Bullet1002.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Fire_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Boss/fire_bullet_%d.png"), 9))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_Area */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Fire_Area"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Boss/Soft.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_GroundBreak */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_GroundBreak"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/GroundBreak/GroundBreak_3028.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_RedCircle */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_RedCircle"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/UI/Target/halo_04.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_RedCircle_2 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_RedCircle_2"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/UI/Target/halo.png")))))
		return E_FAIL;

	///* Prototype_Component_Texture_Sky */
	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Sky"),
	//	CTexture::Create(m_pGraphic_Device, CTexture::TYPE_TEXCUBE, TEXT("../Bin/Resources/Textures/SkyBox/Sky_%d.dds"), 4))))
	//	return E_FAIL;

	///* Prototype_Component_Texture_Effect */
	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Effect"),
	//	CTexture::Create(m_pGraphic_Device, CTexture::TYPE_TEX2D, TEXT("../Bin/Resources/Textures/Explosion/Explosion%d.png"), 90))))
	//	return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/* Prototype_Component_VIBuffer_Terrain */
	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_VIBuffer_Terrain"),
	//	CVIBuffer_Terrain::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Terrain/Height.bmp")))))
	//	return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_VIBuffer_Terrain"),
		CVIBuffer_Terrain::Create(m_pDevice, m_pContext, 19, 34))))
		return E_FAIL;

	/*Prototype_Component_Texture_Mask*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Mask"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Terrain/Mask.dds"), 1))))
		return E_FAIL;

	/*Prototype_Component_Texture_Brush*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Brush"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Terrain/Brush.png"), 1))))
		return E_FAIL;

	///* Prototype_Component_VIBuffer_Instance_Point */
	//CVIBuffer_Instance::INSTANCE_DESC		InstanceDesc{};

	//ZeroMemory(&InstanceDesc, sizeof InstanceDesc);
	//InstanceDesc.vCenter = _float3(0.f, 0.f, 0.f);
	//InstanceDesc.vPivot = InstanceDesc.vCenter;
	//InstanceDesc.vRange = _float3(3.f, 0.f, 3.f);
	//InstanceDesc.vMinScale = _float3(0.3f, 0.3f, 0.3f);
	//InstanceDesc.vMaxScale = _float3(1.f, 1.f, 1.f);
	//InstanceDesc.iNumInstance = 50;
	//InstanceDesc.isLoop = false;
	//InstanceDesc.vLifeTime = _float2(1.5f, 3.0f);

	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_VIBuffer_Instance_Point"),
	//	CVIBuffer_Instance_Point::Create(m_pDevice, m_pContext, InstanceDesc))))
	//	return E_FAIL;

	///* Prototype_Component_Texture_Target */
	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Target"),
	//	CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/UI/Target/halo_04.png"), 1))))
	//	return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Bat*/
	_matrix		BatTransform = XMMatrixIdentity();
	BatTransform = XMMatrixScaling(0.75f, 0.75f, 0.75f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Monster_Bat"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Bat/3001_01.fbx", BatTransform))))
		return E_FAIL;


	/* Prototype_Component_Model_Monster_Plant*/
	_matrix		PlantTransform = XMMatrixIdentity();
	PlantTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Monster_Plant"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Plant/3004_01.fbx", PlantTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Treant*/
	_matrix		TreantTransform = XMMatrixIdentity();
	TreantTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Monster_Treant"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Treant/3013_01.fbx", TreantTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Micro_Skeleton*/
	//_matrix		MonsterTransform = XMMatrixIdentity();
	//MonsterTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Monster_Micro_Skeleton"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Micro_Skeleton/3008_01.fbx", TreantTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Ghost*/
	//_matrix		MonsterTransform = XMMatrixIdentity();
	//MonsterTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Monster_Ghost"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Ghost/3002_01.fbx", TreantTransform))))
		return E_FAIL;
	 
	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	///* Prototype_Component_VIBuffer_Cube */
	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_VIBuffer_Cube"),
	//	CVIBuffer_Cube::Create(m_pGraphic_Device))))
	//	return E_FAIL;

	///*if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_VIBuffer_Terrain"),
	//	CVIBuffer_Terrain::Create(m_pGraphic_Device, 1000, 1000))))
	//	return E_FAIL;*/

	m_strLoadingText = TEXT("콜라이더를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Collider_AABB"),
		CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_AABB))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Collider_OBB"),
		CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_OBB))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Collider_Sphere"),
		CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_SPHERE))))
		return E_FAIL;
	
	m_strLoadingText = TEXT("셰이더를(을) 로딩 중 입니다.");

	/* For.Prototype_Component_Shader_VtxNorTex */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Shader_VtxNorTex"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxNorTex.hlsl"), VTXNORTEX::Elements, VTXNORTEX::iNumElements))))
		return E_FAIL;

	/* For.Prototype_Component_Shader_VtxModel */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Shader_VtxModel"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxModel.hlsl"), VTXMESH::Elements, VTXMESH::iNumElements))))
		return E_FAIL;

	/* For.Prototype_Component_Shader_VtxAnimModel */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Shader_VtxAnimModel"),
		CShader::Create(m_pDevice, m_pContext, TEXT("../Bin/ShaderFiles/Shader_VtxAnimModel.hlsl"), VTXANIMMESH::Elements, VTXANIMMESH::iNumElements))))
		return E_FAIL;


	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");
	/* For.Prototype_GameObject_Terrain */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Terrain"),
		CTerrain::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_TerrainMesh */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_TerrainMesh"),
		CTerrainMesh::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Camera_Free */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Camera_Free"),
		CCamera_Free::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Player */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Player"),
		CPlayer::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Part_Body_Player */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Part_Body_Player"),
		CBody_Player::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Weapon_Bow */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Part_Weapon_Bow"),
		CWeapon::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Shield */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Shield"),
		CShield::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/*-------------------Prototype_GameObject_Projectile-------------------*/
	/* For.Prototype_GameObject_Projectile_Arrow */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Object_Projectile_Arrow"),
		CArrow::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Projectile_Stone */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Object_Projectile_Stone"),
		CStone::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Projectile_Seed */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Projectile_Seed"),
		CSeed::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Projectile_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Projectile_Bullet"),
		CBullet::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/*-------------------Prototype_GameObject_Monster-------------------*/
	/* For.Prototype_GameObject_Monster_Stone_Golem */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_Stone_Golem"),
		CStone_Golem::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Monster_Bat */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_Bat"),
		CBat::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Monster_Plant */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_Plant"),
		CPlant::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Monster_Treant */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_Treant"),
		CTreant::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Monster_Micro_Skeleton */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_Micro_Skeleton"),
		CMicro_Skeleton::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Monster_Ghost */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_Ghost"),
		CGhost::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Monster_Tentacle */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_Tentacle"),
		CTentacle::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Monster_TentacleAttack */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Monster_TentacleAttack"),
		CTentacleAttack::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/*-------------------Prototype_GameObject_UI-------------------*/
	/* For.Prototype_GameObject_Target */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Target"),
		CTarget::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_LevelUI */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_LevelUI"),
		CLevelUI::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_LevelUp */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_LevelUp"),
		CLevelUp::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_SkillBg */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_SkillBg"),
		CSkillBg::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_SkillButton */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_SkillButton"),
		CSkillButton::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_AngelButton */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_AngelButton"),
		CAngelButton::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Skill */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Skill"),
		CSkill::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_AngelSkill */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_AngelSkill"),
		CAngelSkill::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Miscellaneous */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Miscellaneous"),
		CMiscellaneous::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_GameOverBg */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_GameOverBg"),
		CGameOverBg::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_GameOverButton */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_GameOverButton"),
		CGameOverButton::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_MonsterHpBar */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_MonsterHpBar"),
		CMonsterHpBar::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_PlayerHpBar */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_PlayerHpBar"),
		CPlayerHpBar::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_BossHpBar */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_BossHpBar"),
		CBossHpBar::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/*-------------------Prototype_GameObject_Object-------------------*/
	/* For.Prototype_GameObject_Object */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Object"),
		CObject::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Obstacle_Box */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Obstacle_Box"),
		CBox::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Obstacle_Water */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Obstacle_Water"),
		CWater::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Obstacle_Splinter */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Obstacle_Splinter"),
		CSplinter::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Obstacle_Gear */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Obstacle_Gear"),
		CGear::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Obstacle_Wheel */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Obstacle_Wheel"),
		CWheel::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Fire_Area */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Fire_Area"),
		CArea::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_RedCircle */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_RedCircle"),
		CRedCircle::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Particle_Red */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Particle_Red"),
		CParticle_Red::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Particle_Fire */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Particle_Fire"),
		CParticle_Fire::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Effect_Trail */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect_Trail"),
		CTrailRenderer::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Effect_FootStep */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect_FootStep"),
		CFootStep::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Effect_LandingEffect */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect_Landing"),
		CLandingEffect::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Effect_DoorOpen */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect_DoorOpen"),
		CDoorOpen::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Effect_Hit */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect_Hit"),
		CHitEffect::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Effect_ProjectileCollision */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect_ProjectileCollision"),
		CProjectileCollision::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Orbit */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Orbit"),
		COrbit::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Coin */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Coin"),
		CCoin::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Freezing */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Freezing"),
		CFreezing::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_AttackSpeed */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_AttackSpeed"),
		CAttackSpeed::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_AttackSpeedBg */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_AttackSpeedBg"),
		CAttackSpeedBg::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_DamageFont */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_DamageFont"),
		CDamageFont::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Advertisement */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Advertisement"),
		CAdvertisement::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_Effect_Dead */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect_Dead"),
		CDeadEffect::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	/* For.Prototype_GameObject_End */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_End"),
		CEnd::Create(m_pDevice, m_pContext))))
		return E_FAIL;
	///* For.Prototype_GameObject_Effect */
	//if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Effect"),
	//	CEffect::Create(m_pGraphic_Device))))
	//	return E_FAIL;

	///* For.Prototype_GameObject_Sky */
	//if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_Sky"),
	//	CSky::Create(m_pGraphic_Device))))
	//	return E_FAIL;
	//
	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage1()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Texture_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Bullet1002.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Bat*/
	_matrix		BatTransform = XMMatrixIdentity();
	BatTransform = XMMatrixScaling(0.75f, 0.75f, 0.75f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Monster_Bat"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Bat/3001_01.fbx", BatTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Plant*/
	_matrix		PlantTransform = XMMatrixIdentity();
	PlantTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Model_Monster_Plant"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Plant/3004_01.fbx", PlantTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage2()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	//---------------------------------------몬스터 체력바 몬스터 배치하고 옮겨---------------------------------
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Texture_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Bullet1002.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Bat*/
	_matrix		BatTransform = XMMatrixIdentity();
	BatTransform = XMMatrixScaling(0.75f, 0.75f, 0.75f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE2, TEXT("Prototype_Component_Model_Monster_Bat"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Bat/3001_01.fbx", BatTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage3()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	//---------------------------------------몬스터 체력바 몬스터 배치하고 옮겨---------------------------------
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Texture_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Bullet1002.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Treant*/
	_matrix		TreantTransform = XMMatrixIdentity();
	TreantTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Model_Monster_Treant"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Treant/3013_01.fbx", TreantTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE3, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage4()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Bat*/
	_matrix		BatTransform = XMMatrixIdentity();
	BatTransform = XMMatrixScaling(0.75f, 0.75f, 0.75f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Monster_Bat"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Bat/3001_01.fbx", BatTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/* Prototype_Component_Model_Monster_Micro_Skeleton*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Monster_Micro_Skeleton"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Micro_Skeleton/3008_01.fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE4, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage5()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_AngelNPC */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Texture_AngelNPC"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Angel/Angel.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Banner */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Texture_Banner"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Skill/UICommon_Title_Blue.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE5, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	/* For.Prototype_GameObject_AngelNPC */
	if (FAILED(m_pGameInstance->Add_Prototype(TEXT("Prototype_GameObject_AngelNPC"),
		CAngelNPC::Create(m_pDevice, m_pContext))))
		return E_FAIL;

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage6()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Treant*/
	_matrix		TreantTransform = XMMatrixIdentity();
	TreantTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Monster_Treant"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Treant/3013_01.fbx", TreantTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/* Prototype_Component_Model_Monster_Micro_Skeleton*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Monster_Micro_Skeleton"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Micro_Skeleton/3008_01.fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Obstacle_Wheel */
	//_matrix		TransformMatrix = XMMatrixIdentity();
	//TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE6, TEXT("Prototype_Component_Model_Obstacle_Wheel"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Wheel/2007.fbx", TransformMatrix))))
		return E_FAIL;

	//m_strLoadingText = TEXT("콜라이더를(을) 로딩 중 입니다.");

	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Collider_AABB"),
	//	CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_AABB))))
	//	return E_FAIL;

	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Collider_OBB"),
	//	CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_OBB))))
	//	return E_FAIL;

	//if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE1, TEXT("Prototype_Component_Collider_Sphere"),
	//	CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_SPHERE))))
	//	return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage7()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Treant*/
	_matrix		TreantTransform = XMMatrixIdentity();
	TreantTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Monster_Treant"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Treant/3013_01.fbx", TreantTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE7, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage8()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	/* Prototype_Component_Texture_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Texture_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Bullet1002.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE8, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage9()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	/* Prototype_Component_Texture_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Texture_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Bullet1002.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Stone_Golem*/
	_matrix		StoneGolemTransform = XMMatrixIdentity();
	StoneGolemTransform = XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Monster_Stone_Golem"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/RockGolem/3006_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Ghost*/
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Monster_Ghost"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Ghost/3002_01.fbx", StoneGolemTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_Bat*/
	_matrix		BatTransform = XMMatrixIdentity();
	BatTransform = XMMatrixScaling(0.75f, 0.75f, 0.75f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Monster_Bat"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Bat/3001_01.fbx", BatTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE9, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Stage10()
{
	m_strLoadingText = TEXT("텍스쳐를(을) 로딩 중 입니다.");
	/* Prototype_Component_Texture_MonsterHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_Blood_BG.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_MonsterHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Monster.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_MonsterReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_MonsterReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/MonsterHp/BattleUI_FG_Reduce.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_BossHpBg */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_BossHpBg"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/BossHp/BattleUI_Exp0.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_BossHp */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_BossHp"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/BossHp/BattleUI_BossHP.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_BossReduce */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_BossReduce"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/BossHp/BattleUI_BossHPReduce.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_BossIcon */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_BossIcon"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/Hp/BossHp/BattleUI_BossIcon.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Bullet1002.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_Bullet */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_Fire_Bullet"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Boss/fire_bullet_%d.png"), 9))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_Area */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_Fire_Area"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/Monster/Projectile/Bullet/Boss/Soft.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_GroundBreak */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_GroundBreak"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/GroundBreak/GroundBreak_3028.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_RedCircle */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_RedCircle"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/UI/Target/halo_04.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_RedCircle_2 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_RedCircle_2"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Models/UI/Target/halo.png")))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_1 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_Fire_1"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Fire/Fire1/eff_Fire Loop_%d.png"), 16))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_2 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_Fire_2"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Fire/Fire2/eff_fire_%d.png"), 17))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_3 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_Fire_3"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Fire/Fire3/eff_fire_%d.png"), 12))))
		return E_FAIL;

	/* Prototype_Component_Texture_Fire_4 */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_Fire_4"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/Effect/Fire/Fire4/eff_fire_stage_%d.png"), 12))))
		return E_FAIL;

	/* Prototype_Component_Texture_End */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Texture_End"),
		CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/UI/End/end.png")))))
		return E_FAIL;

	m_strLoadingText = TEXT("모델을(를) 로딩 중 입니다.");
	/*-------------------Prototype_Component_Model_Monster-------------------*/
	/* Prototype_Component_Model_Monster_Tentacle*/
	_matrix		TentacleTransform = XMMatrixIdentity();
	TentacleTransform = XMMatrixScaling(2.f, 2.f, 2.f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Monster_Tentacle"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_ANIM, "../Bin/Resources/Models/Monster/Tentacle/3028_01.fbx", TentacleTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Monster_TentacleAttack*/
	_matrix		TentacleAttTransform = XMMatrixIdentity();
	TentacleAttTransform = XMMatrixScaling(2.f, 1.f, 2.f)/* * XMMatrixRotationY(XMConvertToRadians(180.0f))*/;
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Monster_TentacleAttack"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Tentacle/TentacleAtt/AIMove1061Hand.fbx", TentacleAttTransform))))
		return E_FAIL;

	_matrix		TransformMatrix = XMMatrixIdentity();
	TransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.0f));

	/*-------------------Prototype_Component_Model_Map-------------------*/
	/* Prototype_Component_Model_Map */
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Map1"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map1/Map010102 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Map2"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map2/Map040103 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Map3"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map3/Map060201 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Map4"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Map/Map4/Map010203 (merge).fbx", TransformMatrix))))
		return E_FAIL;

	/*-------------------Prototype_Component_Model_Monster_Projectile-------------------*/
	/* Prototype_Component_Model_Projectile_Stone*/
	_matrix		StoneTransform = XMMatrixIdentity();
	StoneTransform = XMMatrixScaling(0.03f, 0.03f, 0.03f);
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Projectile_Stone"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Stone.fbx", StoneTransform))))
		return E_FAIL;

	/* Prototype_Component_Model_Projectile_Seed*/
	_matrix		SeedTransform = XMMatrixIdentity();
	SeedTransform = XMMatrixScaling(0.7f, 0.7f, 0.7f) * XMMatrixRotationY(XMConvertToRadians(180.0f));
	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Model_Projectile_Seed"),
		CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/Monster/Projectile/Seed/1005_02.fbx", SeedTransform))))
		return E_FAIL;

	m_strLoadingText = TEXT("객체를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Add_Prototype(LEVEL_STAGE10, TEXT("Prototype_Component_Collider_AABB"),
		CCollider::Create(m_pDevice, m_pContext, CCollider::TYPE_AABB))))
		return E_FAIL;

	m_strLoadingText = TEXT("로딩이 완료되었습니다.");

	m_isFinished = true;

	return S_OK;
}

CLoader * CLoader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eNextLevelID)
{
	CLoader*		pInstance = new CLoader(pDevice, pContext);

	if (FAILED(pInstance->Initialize(eNextLevelID)))
	{
		MSG_BOX(TEXT("Failed To Created : CLoader"));

		Safe_Release(pInstance);
	}

	return pInstance;
}


void CLoader::Free()
{
	WaitForSingleObject(m_hThread, INFINITE);

	//CoUninitialize();

	DeleteObject(m_hThread);

	CloseHandle(m_hThread);

	DeleteCriticalSection(&m_Critical_Section);

	Safe_Release(m_pGameInstance);
	Safe_Release(m_pDevice);
	Safe_Release(m_pContext);
}

