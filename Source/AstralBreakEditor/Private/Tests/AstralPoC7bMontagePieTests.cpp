// AssetPipeline PoC-7b 시험 — 파이프라인이 만든 몽타주(클립 + 노티파이 메타)가 '능력 경유'로 게임 안에서 판정까지 도는가
// (증거 묶음 AssetPipeline/poc/poc7b/R20261201_1318 · 설계 stage2_design.md). Git 에 넣지 않는 시험 파일이다 — 지우고 다시 빌드하면 흔적이 없다.
//
// 운영 데이터는 건드리지 않는다. 시험 경로의 복제본(능력 BP → AbilitySet → 장비 계열 → 무기 정의)을 쓰고, 그 무기 정의를
// 기존 디버그 명령 EquipWeapon 으로 쥔다. 무기 정의는 PrimaryAssetId 로 찾는데 스캔 경로가 /Game/Equipment 뿐이라
// (Config/DefaultGame.ini), 시험 폴더를 스캔 경로에 메모리로만 더한다(ini 는 그대로 · 에디터를 끄면 사라진다).
//
//   콘솔  AssetPipeline.PoC7b.Equip [test|control]   PIE 에서 시험 낫(1타 = 4c 내려치기) / 운영 낫을 쥔다
//   시험  AssetPipeline.PoC7b.MeleeJudge              리슨 1인 PIE · CombatTestMap — 운영 낫(대조군) → 시험 낫, 같은 시행 9개씩
//
// 이 시험은 재는 것이 일이다 — 판정(맞았는가 · 언제 · 날이 어디를 지났는가)은 값으로 찍고(ASTRAL_PIETEST P7B|…) 묶음의 스크립트가 읽는다.
// 시험 자체의 통과 / 실패는 '능력이 발동했는가'까지만 본다.

#include "CoreMinimal.h"

#include "Character/AstralCharacter.h"
#include "Engine/AssetManager.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Equipment/AstralWeaponDefinition.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"

namespace AstralPoC7b
{
	const TCHAR* const TestWeaponFolder = TEXT("/Game/Animation/Test/AssetPipeline/PoC7b_R20261201_1318/equipment");
	const TCHAR* const TestWeaponName = TEXT("DA_WD_Sickle1_PoC7b");
	const TCHAR* const ControlWeaponName = TEXT("DA_WD_Sickle1");
	const TCHAR* const WeaponTypeName = TEXT("AstralWeaponDefinition");

	/** 시험 폴더의 무기 정의를 애셋 매니저가 찾게 한다 — 메모리에만(설정 파일 불변). 이미 보이면 아무것도 하지 않는다 */
	bool EnsureTestWeaponScanned()
	{
		UAssetManager& AssetManager = UAssetManager::Get();
		const FPrimaryAssetId TestId{ FPrimaryAssetType(WeaponTypeName), FName(TestWeaponName) };
		if (!AssetManager.GetPrimaryAssetPath(TestId).IsValid())
		{
			AssetManager.ScanPathsForPrimaryAssets(FPrimaryAssetType(WeaponTypeName), { FString(TestWeaponFolder) }, UAstralWeaponDefinition::StaticClass(), /*bHasBlueprintClasses=*/false, /*bIsEditorOnly=*/false, /*bForceSynchronousScan=*/true);
		}
		return AssetManager.GetPrimaryAssetPath(TestId).IsValid();
	}

	void EquipCommand(const TArray<FString>& Args, UWorld* World)
	{
		const bool bControl = Args.Num() > 0 && Args[0].Equals(TEXT("control"), ESearchCase::IgnoreCase);
		APlayerController* PC = (World && World->GetGameInstance()) ? World->GetGameInstance()->GetFirstLocalPlayerController(World) : nullptr;
		AAstralCharacter* Pawn = PC ? Cast<AAstralCharacter>(PC->GetPawn()) : nullptr;
		if (!Pawn)
		{
			UE_LOG(LogTemp, Warning, TEXT("AssetPipeline.PoC7b.Equip: 히어로 폰이 없다 — PIE 안에서 쓴다"));
			return;
		}
		if (!bControl && !EnsureTestWeaponScanned())
		{
			UE_LOG(LogTemp, Warning, TEXT("AssetPipeline.PoC7b.Equip: 시험 무기 정의 %s 를 %s 에서 찾지 못했다"), TestWeaponName, TestWeaponFolder);
			return;
		}
		// 기존 디버그 명령 그대로 — 전체 해제 뒤 그 무기 하나만 쥔다(원래 로드아웃은 PIE 를 다시 켜면 돌아온다)
		Pawn->EquipWeapon(bControl ? ControlWeaponName : TestWeaponName);
		UE_LOG(LogTemp, Display, TEXT("AssetPipeline.PoC7b.Equip: %s"), bControl ? ControlWeaponName : TestWeaponName);
	}

	FAutoConsoleCommandWithWorldAndArgs GEquipCommand(
		TEXT("AssetPipeline.PoC7b.Equip"),
		TEXT("PoC-7b: PIE 에서 시험 낫(기본 공격 1타 = 파이프라인 4c 내려치기)을 쥔다. 인자 control = 운영 낫으로 되돌린다"),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&EquipCommand));
}

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AstralPieTestHelpers.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/AstralAbilitySystemComponent.h"
#include "AbilitySystem/Attributes/AstralHealthSet.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Character/Components/AstralHealthComponent.h"
#include "Character/Enemy/AstralCombatCharacter.h"
#include "Character/Enemy/AstralEnemySpawnSubsystem.h"
#include "Character/Hero/Components/AstralTargetingComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Equipment/AstralEquipmentInstance.h"
#include "Equipment/AstralEquipmentManagerComponent.h"
#include "Equipment/AstralWeaponActor.h"
#include "GameFramework/Controller.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "GameplayTagContainer.h"
#include "Player/AstralPlayerController.h"

namespace AstralPoC7bPie
{
	using namespace AstralPieTest;

	const TCHAR* const MapPath = TEXT("/Game/Maps/CombatTestMap");
	const TCHAR* const MapName = TEXT("CombatTestMap");
	const TCHAR* const EnemyClassPath = TEXT("/Game/Characters/Enemy/BP_Enemy_Melee.BP_Enemy_Melee_C");

	// 태그는 런타임 모듈이 내보내지 않는다 — 이름으로 찾는다
	const TCHAR* const AttackInputTagName = TEXT("InputTag.Attack.Basic");
	const TCHAR* const AttackActiveTagName = TEXT("Ability.Attack.Basic.Melee");
	const TCHAR* const WindowOpenTagName = TEXT("GameplayEvent.ComboWindowOpen");
	const TCHAR* const EventTagNames[] = {
		TEXT("GameplayEvent.WeaponTrace.Begin"), TEXT("GameplayEvent.WeaponTrace.End"),
		TEXT("GameplayEvent.ComboWindowOpen"), TEXT("GameplayEvent.ComboBranch") };

	constexpr float SturdyHealth = 100000.f;

	// CombatTestMap 좌표 — 맵의 더미(x < 0)와 떨어진 NavMesh 위 (AstralHeroUltPieTests 와 같은 자리). 히어로는 +X 를 본다
	const FVector HeroLocation(1100.0, -400.0, 92.0);
	const FVector ParkLocation(1100.0, 900.0, 92.0);

	struct FTrialSetup
	{
		const TCHAR* Name = TEXT("");
		/** 적을 히어로 기준 (앞, 옆) cm 에 둔다. false 면 멀리 세워 둔다 */
		bool bEnemy = false;
		float Forward = 0.f;
		float Side = 0.f;
		bool bLockOn = false;
		/** 콤보 창이 열린 뒤 0.05초에 한 번 더 누른다 */
		bool bComboPress = false;
		/** 0 이상이면 첫 입력 뒤 그 시각(초)에 한 번 더 누른다 — 창 전 입력('early') · 입력 시각 훑기('pressNNN')에 쓴다 */
		float EarlyPressAt = -1.f;
		/** 처음 0.6초 동안 +Y 로 이동 입력을 넣는다 */
		bool bMoveInput = false;
	};

	struct FTrial
	{
		FString Weapon;
		FTrialSetup Setup;

		double PressTime = -1.0;
		bool bReleased = false;
		double WindowOpenTime = -1.0;
		double SecondPressTime = -1.0;
		bool bSecondReleased = false;
		double EarlyPressTime = -1.0;
		bool bEarlyReleased = false;

		bool bLocked = false;
		bool bSawActive = false;
		double ActiveFrom = -1.0;
		double ActiveTo = -1.0;

		uint64 LastFrame = 0;
		int32 NumSamples = 0;

		/** 능력이 끝나고 몽타주 인스턴스(블렌드아웃 포함)가 다 사라진 시각 — 그 뒤 조금 더 본다(뒤늦은 이벤트) */
		double IdleSince = -1.0;

		FVector StartLocation = FVector::ZeroVector;
		float StartYaw = 0.f;
		FVector EnemyStart = FVector::ZeroVector;
		float EnemyHealthStart = 0.f;
	};

	struct FContext : FContextBase
	{
		TWeakObjectPtr<AAstralCombatCharacter> Enemy;
		TSharedPtr<FTrial> Trial;
		TArray<TPair<FGameplayTag, FDelegateHandle>> EventHandles;
	};

	// ─── 조회 (리슨 1인 — 서버 월드가 곧 자기 자리다) ───

	APlayerController* LocalPC(const UWorld* World)
	{
		const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
		return GameInstance ? GameInstance->GetFirstLocalPlayerController(World) : nullptr;
	}

	AAstralCharacter* Hero(const UWorld* World)
	{
		const APlayerController* PC = LocalPC(World);
		return PC ? Cast<AAstralCharacter>(PC->GetPawn()) : nullptr;
	}

	UAstralAbilitySystemComponent* HeroASC(const UWorld* World)
	{
		const AAstralPlayerController* PC = Cast<AAstralPlayerController>(LocalPC(World));
		return PC ? PC->GetAstralAbilitySystemComponent() : nullptr;
	}

	float HealthOf(const AActor* Actor)
	{
		const UAstralHealthComponent* HealthComponent = UAstralHealthComponent::FindHealthComponent(Actor);
		return HealthComponent ? HealthComponent->GetHealth() : -1.f;
	}

	AAstralWeaponActor* HeldWeapon(const AAstralCharacter* Pawn)
	{
		const UAstralEquipmentManagerComponent* Equipment = Pawn ? Pawn->GetEquipmentManagerComponent() : nullptr;
		const UAstralEquipmentInstance* Instance = Equipment ? Equipment->GetFirstInstanceOfType(UAstralEquipmentInstance::StaticClass()) : nullptr;
		return Instance ? Instance->GetFirstSpawnedActorOfType<AAstralWeaponActor>() : nullptr;
	}

	UAnimInstance* HeroAnim(const AAstralCharacter* Pawn)
	{
		return (Pawn && Pawn->GetMesh()) ? Pawn->GetMesh()->GetAnimInstance() : nullptr;
	}

	/** 그 몽타주의 재생 위치 — 블렌드아웃 중인 인스턴스도 본다(Montage_GetPosition 은 활성 인스턴스만 본다). 없으면 -1 */
	float MontagePositionIncludingBlendOut(const UAnimInstance* Anim, const UAnimMontage* Montage)
	{
		if (Anim && Montage)
		{
			for (const FAnimMontageInstance* Instance : Anim->MontageInstances)
			{
				if (Instance && Instance->Montage == Montage)
				{
					return Instance->GetPosition();
				}
			}
		}
		return -1.f;
	}

	/** 부여된 기본 근접 능력의 클래스 이름(들) — 운영 것인지 복제본인지 */
	FString MeleeAbilityClasses(const UAbilitySystemComponent* ASC)
	{
		FString Out;
		if (ASC)
		{
			for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
			{
				const FString ClassName = Spec.Ability ? Spec.Ability->GetClass()->GetName() : FString();
				if (ClassName.Contains(TEXT("BasicAttack_Melee")))
				{
					Out += FString::Printf(TEXT("%s%s(source %s)"), Out.IsEmpty() ? TEXT("") : TEXT(" + "), *ClassName, *GetNameSafe(Spec.SourceObject.Get()));
				}
			}
		}
		return Out;
	}

	FString Describe(const FContext& Ctx)
	{
		const UWorld* World = FindAuthorityWorld();
		const AAstralCharacter* Pawn = Hero(World);
		const UAnimInstance* Anim = HeroAnim(Pawn);
		return FString::Printf(TEXT("map '%s', hero %s hp %.0f, weapon %s, melee ability [%s], montage %s, enemy %s hp %.0f, trial %s/%s"),
			*MapOf(World), *GetNameSafe(Pawn), HealthOf(Pawn), *GetNameSafe(HeldWeapon(Pawn)), *MeleeAbilityClasses(HeroASC(World)),
			*GetNameSafe(Anim ? Anim->GetCurrentActiveMontage() : nullptr),
			Ctx.Enemy.IsValid() ? *Ctx.Enemy->GetName() : TEXT("none"), HealthOf(Ctx.Enemy.Get()),
			Ctx.Trial ? *Ctx.Trial->Weapon : TEXT("-"), Ctx.Trial ? Ctx.Trial->Setup.Name : TEXT("-"));
	}

	void Wait(const TSharedRef<FContext>& Ctx, const TCHAR* What, double TimeoutSeconds, TFunction<bool()> Condition)
	{
		WaitUntil(Ctx, What, TimeoutSeconds, MoveTemp(Condition), [Ctx]() { return Describe(*Ctx); });
	}

	// ─── 이벤트 구독 — 노티파이 → SendGameplayEventToActor → ASC 에 닿은 순간의 몽타주 위치를 찍는다 ───

	void RegisterEventTaps(const TSharedRef<FContext>& Ctx, UAbilitySystemComponent* ASC)
	{
		for (const TCHAR* TagName : EventTagNames)
		{
			const FGameplayTag Tag = FGameplayTag::RequestGameplayTag(TagName);
			TWeakPtr<FContext> Weak = Ctx;
			const FDelegateHandle Handle = ASC->GenericGameplayEventCallbacks.FindOrAdd(Tag).AddLambda([Weak, Tag](const FGameplayEventData* Payload)
			{
				const TSharedPtr<FContext> Pinned = Weak.Pin();
				if (!Pinned.IsValid() || !Pinned->Trial.IsValid() || Pinned->Trial->PressTime < 0.0)
				{
					return;
				}
				FTrial& Trial = *Pinned->Trial;
				const UWorld* World = FindAuthorityWorld();
				const UAnimInstance* Anim = HeroAnim(Hero(World));
				const UAnimMontage* Active = Anim ? Anim->GetCurrentActiveMontage() : nullptr;
				const UAnimMontage* Source = Payload ? Cast<UAnimMontage>(Payload->OptionalObject.Get()) : nullptr;
				const double Time = World ? World->GetTimeSeconds() - Trial.PressTime : -1.0;
				if (Tag == FGameplayTag::RequestGameplayTag(WindowOpenTagName) && Trial.WindowOpenTime < 0.0)
				{
					Trial.WindowOpenTime = Time;
				}
				UE_LOG(LogTemp, Display, TEXT("ASTRAL_PIETEST P7B|E|%s|%s|%s|%.4f|%s|%.4f|%s|%.4f"),
					*Trial.Weapon, Trial.Setup.Name, *Tag.ToString(), Time,
					*GetNameSafe(Active), (Anim && Active) ? Anim->Montage_GetPosition(Active) : -1.f,
					*GetNameSafe(Source), MontagePositionIncludingBlendOut(Anim, Source));
			});
			Ctx->EventHandles.Emplace(Tag, Handle);
		}
	}

	void UnregisterEventTaps(FContext& Ctx, UAbilitySystemComponent* ASC)
	{
		if (ASC)
		{
			for (const TPair<FGameplayTag, FDelegateHandle>& Pair : Ctx.EventHandles)
			{
				if (FGameplayEventMulticastDelegate* Delegate = ASC->GenericGameplayEventCallbacks.Find(Pair.Key))
				{
					Delegate->Remove(Pair.Value);
				}
			}
		}
		Ctx.EventHandles.Reset();
	}

	// ─── 시행 한 번 — 매 틱 불린다. true = 끝 ───

	bool TickTrial(FContext& Ctx)
	{
		if (!Ctx.Trial.IsValid())
		{
			return true;
		}
		FTrial& Trial = *Ctx.Trial;
		UWorld* World = FindAuthorityWorld();
		AAstralCharacter* Pawn = Hero(World);
		UAstralAbilitySystemComponent* ASC = HeroASC(World);
		if (!World || !Pawn || !ASC)
		{
			return true;
		}

		const FGameplayTag InputTag = FGameplayTag::RequestGameplayTag(AttackInputTagName);
		const double Now = World->GetTimeSeconds();
		if (Trial.PressTime < 0.0)
		{
			Trial.StartLocation = Pawn->GetActorLocation();
			Trial.StartYaw = Pawn->GetActorRotation().Yaw;
			Trial.EnemyStart = Ctx.Enemy.IsValid() ? Ctx.Enemy->GetActorLocation() : FVector::ZeroVector;
			Trial.EnemyHealthStart = HealthOf(Ctx.Enemy.Get());
			Trial.PressTime = Now;
			ASC->AbilityInputTagPressed(InputTag);
		}
		const double Time = Now - Trial.PressTime;

		if (!Trial.bReleased && Time >= 0.05)
		{
			ASC->AbilityInputTagReleased(InputTag);
			Trial.bReleased = true;
		}

		// 창이 열리기 전의 입력 — 받아지면 안 된다
		if (Trial.Setup.EarlyPressAt >= 0.f && Trial.bReleased)
		{
			if (Trial.EarlyPressTime < 0.0 && Time >= Trial.Setup.EarlyPressAt)
			{
				ASC->AbilityInputTagPressed(InputTag);
				Trial.EarlyPressTime = Time;
			}
			else if (Trial.EarlyPressTime >= 0.0 && !Trial.bEarlyReleased && Time >= Trial.EarlyPressTime + 0.05)
			{
				ASC->AbilityInputTagReleased(InputTag);
				Trial.bEarlyReleased = true;
			}
		}

		// 콤보 창 안의 입력 — 다음 스테이지로 이어져야 한다
		if (Trial.Setup.bComboPress && Trial.WindowOpenTime >= 0.0)
		{
			if (Trial.SecondPressTime < 0.0 && Time >= Trial.WindowOpenTime + 0.05)
			{
				ASC->AbilityInputTagPressed(InputTag);
				Trial.SecondPressTime = Time;
			}
			else if (Trial.SecondPressTime >= 0.0 && !Trial.bSecondReleased && Time >= Trial.SecondPressTime + 0.05)
			{
				ASC->AbilityInputTagReleased(InputTag);
				Trial.bSecondReleased = true;
			}
		}

		if (Trial.Setup.bMoveInput && Time < 0.6)
		{
			Pawn->AddMovementInput(FVector(0.0, 1.0, 0.0), 1.f);
		}

		const bool bActive = ASC->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(AttackActiveTagName));
		if (bActive)
		{
			if (!Trial.bSawActive)
			{
				Trial.bSawActive = true;
				Trial.ActiveFrom = Time;
			}
			Trial.ActiveTo = Time;
		}

		const UAnimInstance* Anim = HeroAnim(Pawn);
		const UAnimMontage* Montage = Anim ? Anim->GetCurrentActiveMontage() : nullptr;

		// 표본 — 엔진 프레임당 한 번 (지연 명령은 한 프레임에 여러 번 불릴 수 있다)
		if (GFrameCounter != Trial.LastFrame)
		{
			Trial.LastFrame = GFrameCounter;
			++Trial.NumSamples;
			const AAstralWeaponActor* Weapon = HeldWeapon(Pawn);
			const FVector Location = Pawn->GetActorLocation();
			const FVector TraceStart = Weapon ? Weapon->GetTraceStartLocation() : FVector::ZeroVector;
			const FVector TraceEnd = Weapon ? Weapon->GetTraceEndLocation() : FVector::ZeroVector;
			const FVector EnemyLocation = Ctx.Enemy.IsValid() ? Ctx.Enemy->GetActorLocation() : FVector::ZeroVector;
			UE_LOG(LogTemp, Display, TEXT("ASTRAL_PIETEST P7B|F|%s|%s|%.4f|%s|%.4f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.1f|%d|%.2f|%.2f"),
				*Trial.Weapon, Trial.Setup.Name, Time, *GetNameSafe(Montage), (Anim && Montage) ? Anim->Montage_GetPosition(Montage) : -1.f,
				Location.X, Location.Y, Location.Z, Pawn->GetActorRotation().Yaw,
				TraceStart.X, TraceStart.Y, TraceStart.Z, TraceEnd.X, TraceEnd.Y, TraceEnd.Z,
				HealthOf(Ctx.Enemy.Get()), bActive ? 1 : 0, EnemyLocation.X, EnemyLocation.Y);
		}

		// 끝 — 능력이 꺼지고 블렌드아웃까지 다 끝난 뒤 0.15초를 더 본다(블렌드아웃 중에 오는 ComboBranch 를 받는다)
		const bool bIdle = Time > 0.4 && !bActive && Anim && Anim->MontageInstances.Num() == 0;
		if (!bIdle)
		{
			Trial.IdleSince = -1.0;
		}
		else if (Trial.IdleSince < 0.0)
		{
			Trial.IdleSince = Now;
		}
		return (Trial.IdleSince >= 0.0 && Now - Trial.IdleSince > 0.15) || Time > 12.0;
	}

	// ─── 단계 ───

	void EnqueueSetup(const TSharedRef<FContext>& Ctx)
	{
		RequestPie(Ctx, MapPath, PIE_ListenServer, 1);
		Wait(Ctx, TEXT("the hero is alive on the listen server with its ASC"), 240.0, [Ctx]()
		{
			const UWorld* World = FindServerWorld();
			const AGameStateBase* GameState = World ? World->GetGameState() : nullptr;
			return World && World->HasBegunPlay() && MapOf(World) == MapName && GameState && GameState->PlayerArray.Num() == 1
				&& HealthOf(Hero(World)) > 0.f && HeroASC(World) != nullptr && HeldWeapon(Hero(World)) != nullptr;
		});
		Hold(Ctx, 1.0);
		Do(Ctx, [Ctx]()
		{
			FAutomationTestBase& Test = *Ctx->Test;
			UWorld* World = FindServerWorld();
			AAstralCharacter* Pawn = Hero(World);
			UAstralAbilitySystemComponent* ASC = HeroASC(World);
			UClass* EnemyClass = StaticLoadClass(APawn::StaticClass(), nullptr, EnemyClassPath, nullptr, LOAD_NoWarn);
			UAstralEnemySpawnSubsystem* SpawnSubsystem = World ? World->GetSubsystem<UAstralEnemySpawnSubsystem>() : nullptr;
			if (!Test.TestNotNull(TEXT("hero pawn"), Pawn) || !Test.TestNotNull(TEXT("hero ASC"), ASC)
				|| !Test.TestNotNull(TEXT("enemy class"), EnemyClass) || !Test.TestNotNull(TEXT("enemy spawn subsystem"), SpawnSubsystem))
			{
				Ctx->bAborted = true;
				return;
			}
			AAstralCombatCharacter* Enemy = Cast<AAstralCombatCharacter>(SpawnSubsystem->SpawnEnemy(EnemyClass, FTransform(FRotator(0.0, -90.0, 0.0), ParkLocation)));
			if (!Test.TestNotNull(TEXT("dummy enemy spawned on the server"), Enemy))
			{
				Ctx->bAborted = true;
				return;
			}
			// 더미로 쓴다 — AI 를 뗀다
			if (AController* Controller = Enemy->GetController())
			{
				Controller->UnPossess();
			}
			Ctx->Enemy = Enemy;
			RegisterEventTaps(Ctx, ASC);
			const UCapsuleComponent* HeroCapsule = Pawn->GetCapsuleComponent();
			const UCapsuleComponent* EnemyCapsule = Enemy->GetCapsuleComponent();
			Note(Test, FString::Printf(TEXT("P7B|S|map=%s|hero=%s|hero_r=%.1f|hero_hh=%.1f|enemy=%s|enemy_r=%.1f|enemy_hh=%.1f|test_weapon_scanned=%d"),
				*MapOf(World), *Pawn->GetClass()->GetName(), HeroCapsule->GetScaledCapsuleRadius(), HeroCapsule->GetScaledCapsuleHalfHeight(),
				*Enemy->GetClass()->GetName(), EnemyCapsule->GetScaledCapsuleRadius(), EnemyCapsule->GetScaledCapsuleHalfHeight(),
				AstralPoC7b::EnsureTestWeaponScanned() ? 1 : 0));
		});
		Wait(Ctx, TEXT("the dummy enemy's health set is ready"), 30.0, [Ctx]() { return Ctx->Enemy.IsValid() && HealthOf(Ctx->Enemy.Get()) > 0.f; });
	}

	void EnqueueEquip(const TSharedRef<FContext>& Ctx, const TCHAR* Label, const TCHAR* WeaponName, const TCHAR* ExpectedAbilityClass)
	{
		Do(Ctx, [Ctx, WeaponName]()
		{
			AAstralCharacter* Pawn = Hero(FindServerWorld());
			if (!Ctx->Test->TestTrue(TEXT("the test weapon definition is visible to the asset manager"), AstralPoC7b::EnsureTestWeaponScanned()) || !Pawn)
			{
				Ctx->bAborted = true;
				return;
			}
			Pawn->EquipWeapon(WeaponName);
		});
		Wait(Ctx, TEXT("the weapon is in hand and its melee ability is granted"), 10.0, [WeaponName, ExpectedAbilityClass]()
		{
			const UWorld* World = FindServerWorld();
			const AAstralCharacter* Pawn = Hero(World);
			const UAstralEquipmentManagerComponent* Equipment = Pawn ? Pawn->GetEquipmentManagerComponent() : nullptr;
			const FPrimaryAssetId WeaponId{ FPrimaryAssetType(AstralPoC7b::WeaponTypeName), FName(WeaponName) };
			const TArray<FPrimaryAssetId> WeaponIds = { WeaponId };
			return Equipment && Equipment->MatchesEquippedItems(WeaponIds) && HeldWeapon(Pawn) != nullptr
				&& MeleeAbilityClasses(HeroASC(World)).StartsWith(FString(ExpectedAbilityClass) + TEXT("(source"));
		});
		Hold(Ctx, 0.5);
		Do(Ctx, [Ctx, Label, WeaponName]()
		{
			const UWorld* World = FindServerWorld();
			const AAstralCharacter* Pawn = Hero(World);
			const AAstralWeaponActor* Weapon = HeldWeapon(Pawn);
			Note(*Ctx->Test, FString::Printf(TEXT("P7B|Q|%s|weapon_id=%s|weapon_actor=%s|attach_socket=%s|melee_ability=%s"),
				Label, WeaponName, Weapon ? *Weapon->GetClass()->GetName() : TEXT("none"),
				Weapon ? *Weapon->GetAttachParentSocketName().ToString() : TEXT("none"), *MeleeAbilityClasses(HeroASC(World))));
		});
	}

	void EnqueueTrial(const TSharedRef<FContext>& Ctx, const TCHAR* Label, const FTrialSetup& Setup)
	{
		Do(Ctx, [Ctx, Label, Setup]()
		{
			UWorld* World = FindServerWorld();
			AAstralCharacter* Pawn = Hero(World);
			APlayerController* PC = LocalPC(World);
			if (!Pawn || !PC || !Ctx->Enemy.IsValid())
			{
				Ctx->Test->AddError(FString::Printf(TEXT("trial %s/%s: hero or enemy is gone"), Label, Setup.Name));
				Ctx->bAborted = true;
				return;
			}
			if (UAstralTargetingComponent* Targeting = UAstralTargetingComponent::FindTargetingComponent(Pawn))
			{
				Targeting->ClearLock();
			}
			Pawn->TeleportTo(HeroLocation, FRotator::ZeroRotator);
			Pawn->SetActorRotation(FRotator::ZeroRotator);
			PC->SetControlRotation(FRotator::ZeroRotator);

			const FVector EnemyLocation = Setup.bEnemy ? HeroLocation + FVector(Setup.Forward, Setup.Side, 0.0) : ParkLocation;
			Ctx->Enemy->TeleportTo(EnemyLocation, (HeroLocation - EnemyLocation).GetSafeNormal2D().Rotation());
			if (UAbilitySystemComponent* EnemyASC = Ctx->Enemy->GetAbilitySystemComponent())
			{
				EnemyASC->SetNumericAttributeBase(UAstralHealthSet::GetMaxHealthAttribute(), SturdyHealth);
				EnemyASC->SetNumericAttributeBase(UAstralHealthSet::GetHealthAttribute(), SturdyHealth);
			}

			Ctx->Trial = MakeShared<FTrial>();
			Ctx->Trial->Weapon = Label;
			Ctx->Trial->Setup = Setup;
		});
		Hold(Ctx, 0.7);
		if (Setup.bLockOn)
		{
			// 몸은 +X, 시점만 적 쪽 — 그 상태로 락온한다 (AstralHeroUltPieTests U9 와 같은 순서)
			Do(Ctx, [Ctx]()
			{
				UWorld* World = FindServerWorld();
				if (APlayerController* PC = LocalPC(World))
				{
					PC->SetControlRotation((Ctx->Enemy->GetActorLocation() - HeroLocation).GetSafeNormal2D().Rotation());
				}
			});
			Hold(Ctx, 0.5);
			Do(Ctx, [Ctx]()
			{
				UAstralTargetingComponent* Targeting = UAstralTargetingComponent::FindTargetingComponent(Hero(FindServerWorld()));
				Ctx->Trial->bLocked = Targeting && Targeting->TryLockOn();
			});
			Hold(Ctx, 0.1);
		}
		Wait(Ctx, TEXT("the attack trial runs to its end"), 20.0, [Ctx]() { return TickTrial(*Ctx); });
		Do(Ctx, [Ctx]()
		{
			if (!Ctx->Trial.IsValid())
			{
				return;
			}
			const FTrial& Trial = *Ctx->Trial;
			UWorld* World = FindServerWorld();
			AAstralCharacter* Pawn = Hero(World);
			const FVector End = Pawn ? Pawn->GetActorLocation() : FVector::ZeroVector;
			const FVector EnemyEnd = Ctx->Enemy.IsValid() ? Ctx->Enemy->GetActorLocation() : FVector::ZeroVector;
			Ctx->Test->TestTrue(FString::Printf(TEXT("%s/%s: the melee ability became active"), *Trial.Weapon, Trial.Setup.Name), Trial.bSawActive);
			Note(*Ctx->Test, FString::Printf(
				TEXT("P7B|T|%s|%s|active=%.4f>%.4f|start=%.2f,%.2f,%.2f|yaw0=%.2f|end=%.2f,%.2f,%.2f|yaw1=%.2f|enemy0=%.2f,%.2f,%.2f|enemy1=%.2f,%.2f,%.2f|hp=%.1f>%.1f|locked=%d|window_open=%.4f|second_press=%.4f|early_press=%.4f|samples=%d"),
				*Trial.Weapon, Trial.Setup.Name, Trial.ActiveFrom, Trial.ActiveTo,
				Trial.StartLocation.X, Trial.StartLocation.Y, Trial.StartLocation.Z, Trial.StartYaw,
				End.X, End.Y, End.Z, Pawn ? Pawn->GetActorRotation().Yaw : 0.f,
				Trial.EnemyStart.X, Trial.EnemyStart.Y, Trial.EnemyStart.Z, EnemyEnd.X, EnemyEnd.Y, EnemyEnd.Z,
				Trial.EnemyHealthStart, HealthOf(Ctx->Enemy.Get()), Trial.bLocked ? 1 : 0,
				Trial.WindowOpenTime, Trial.SecondPressTime, Trial.EarlyPressTime, Trial.NumSamples));
			if (UAstralTargetingComponent* Targeting = UAstralTargetingComponent::FindTargetingComponent(Pawn))
			{
				Targeting->ClearLock();
			}
			Ctx->Trial.Reset();
		});
		Hold(Ctx, 0.5);
	}

	void EnqueueAll(FAutomationTestBase& Test)
	{
		TSharedRef<FContext> Ctx = MakeShared<FContext>();
		Ctx->Test = &Test;

		// 같은 시행을 운영 낫(대조군) → 시험 낫 순서로
		TArray<FTrialSetup> Setups;
		{ FTrialSetup S; S.Name = TEXT("solo"); Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("hit100"); S.bEnemy = true; S.Forward = 100.f; Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("hit160"); S.bEnemy = true; S.Forward = 160.f; Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("hit220"); S.bEnemy = true; S.Forward = 220.f; Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("hit280"); S.bEnemy = true; S.Forward = 280.f; Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("combo"); S.bComboPress = true; Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("early"); S.EarlyPressAt = 0.12f; Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("lockside"); S.bEnemy = true; S.Side = 220.f; S.bLockOn = true; Setups.Add(S); }
		{ FTrialSetup S; S.Name = TEXT("moveinput"); S.bMoveInput = true; Setups.Add(S); }
		// 입력 시각 훑기 — 두 번째 입력을 첫 입력 뒤 그 시각에 넣어, 실제로 받아지는 구간(실효 콤보 창)을 잰다
		static const TCHAR* const PressNames[] = { TEXT("press062"), TEXT("press066"), TEXT("press070"), TEXT("press074"), TEXT("press078"), TEXT("press082"),
			TEXT("press086"), TEXT("press090"), TEXT("press094"), TEXT("press098"), TEXT("press102") };
		for (int32 Index = 0; Index < UE_ARRAY_COUNT(PressNames); ++Index)
		{
			FTrialSetup S;
			S.Name = PressNames[Index];
			S.EarlyPressAt = 0.62f + 0.04f * Index;
			Setups.Add(S);
		}

		EnqueueSetup(Ctx);

		EnqueueEquip(Ctx, TEXT("control"), AstralPoC7b::ControlWeaponName, TEXT("GA_Hero_BasicAttack_Melee_C"));
		for (const FTrialSetup& Setup : Setups)
		{
			EnqueueTrial(Ctx, TEXT("control"), Setup);
		}

		EnqueueEquip(Ctx, TEXT("test"), AstralPoC7b::TestWeaponName, TEXT("GA_Hero_BasicAttack_Melee_PoC7b_C"));
		for (const FTrialSetup& Setup : Setups)
		{
			EnqueueTrial(Ctx, TEXT("test"), Setup);
		}

		Do(Ctx, [Ctx]() { UnregisterEventTaps(*Ctx, HeroASC(FindServerWorld())); });
		// 실패로 건너뛰었어도 구독은 푼다
		Step([Ctx]() -> bool
		{
			UnregisterEventTaps(*Ctx, HeroASC(FindAuthorityWorld()));
			return true;
		});
		EndPie(Ctx);
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAstralPoC7bMeleeJudgePieTest, "AssetPipeline.PoC7b.MeleeJudge", EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
bool FAstralPoC7bMeleeJudgePieTest::RunTest(const FString& Parameters)
{
	AstralPoC7bPie::EnqueueAll(*this);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
