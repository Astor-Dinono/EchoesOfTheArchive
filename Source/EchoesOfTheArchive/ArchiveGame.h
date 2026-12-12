#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "ArchiveRules.h"
#include "ArchiveGame.generated.h"

class USphereComponent;
class UCameraComponent;
class UAudioComponent;
class USpotLightComponent;
class UStaticMeshComponent;
class UInstancedStaticMeshComponent;
class UMaterialInterface;
class UPointLightComponent;
class USoundBase;
class USoundAttenuation;
class AArchiveMaze;
class AArchiveCurator;

UCLASS()
class ECHOESOFTHEARCHIVE_API AArchiveGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AArchiveGameMode();
    virtual void BeginPlay() override;
    ArchiveRules::Progress Progress;
    UPROPERTY(BlueprintReadOnly, Category="Archive") AArchiveMaze* Maze = nullptr;
    UPROPERTY(BlueprintReadOnly, Category="Archive") AArchiveCurator* Curator = nullptr;
    UFUNCTION(BlueprintPure, Category="Archive") bool IsRunActive() const { return Progress.Active(); }
    FString Notice;
    float NoticeUntil = 0.f;
    void Tell(const FString& Text, float Seconds = 4.f);
    void Lose();
    void Win();
};

UCLASS()
class ECHOESOFTHEARCHIVE_API AArchivePlayer : public ACharacter
{
    GENERATED_BODY()
public:
    AArchivePlayer();
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void Tick(float DeltaSeconds) override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player") UCameraComponent* Camera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player") USpotLightComponent* Flashlight;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance") float WalkSpeed = 340.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance") float SprintSpeed = 530.f;
    UPROPERTY(BlueprintReadOnly, Category="State") float Stamina = 5.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="State") bool bWantsSprint = false;
    UPROPERTY(BlueprintReadOnly, Category="State") bool bSprinting = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="State") bool bLightOn = true;
    UPROPERTY(BlueprintReadWrite, Transient, Category="UI") class UUserWidget* ActivePauseWidget = nullptr;
    float PulseReadyAt = 0.f;
    float NextFootstep = 0.f;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void LookYaw(float Value);
    void LookPitch(float Value);
    UFUNCTION(BlueprintPure, Category="Archive") bool IsRunActive() const;
    UFUNCTION(BlueprintCallable, Category="Player") void ToggleLight();
    UFUNCTION(BlueprintCallable, Category="Player") void Interact();
    UFUNCTION(BlueprintCallable, Category="Player") void Decoy();
    UFUNCTION(BlueprintCallable, Category="Player") void Pulse();
    UFUNCTION(BlueprintCallable, Category="Player") void RestartRun();
};

UCLASS()
class ECHOESOFTHEARCHIVE_API AArchivePickup : public AActor
{
    GENERATED_BODY()
public:
    AArchivePickup();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pickup") USphereComponent* CollectionSphere;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pickup") UStaticMeshComponent* Mesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup") bool bShard = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup") int32 PickupId = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup") float SpinRate = 75.f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Audio") USoundBase* CoinSound = nullptr;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Audio") USoundBase* ShardSound = nullptr;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Audio") float PickupSoundVolume = 0.35f;
    UFUNCTION(BlueprintPure, Category="Pickup") bool IsRunActive() const;
    UFUNCTION(BlueprintPure, Category="Audio") USoundAttenuation* GetPickupAttenuation() const;
    UFUNCTION(BlueprintCallable, Category="Pickup") bool TryCollectCoin(AArchivePlayer* Player);
    UFUNCTION(BlueprintCallable, Category="Pickup") bool TryCollectShard(AArchivePlayer* Player);
    FVector BasePosition;
    void Configure(bool IsShard, int32 Id);
};

UCLASS()
class ECHOESOFTHEARCHIVE_API AArchiveMaze : public AActor
{
    GENERATED_BODY()
public:
    AArchiveMaze();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    UPROPERTY(VisibleAnywhere) UInstancedStaticMeshComponent* Walls;
    UPROPERTY(VisibleAnywhere) UInstancedStaticMeshComponent* Floors;
    UPROPERTY(VisibleAnywhere) UInstancedStaticMeshComponent* Trim;
    UPROPERTY(VisibleAnywhere) UInstancedStaticMeshComponent* Books;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Shortcuts") UStaticMeshComponent* PowerGate;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Shortcuts") UStaticMeshComponent* Shelf;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Archive") UStaticMeshComponent* ExitArch;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Archive") UPointLightComponent* ExitLight;
    UPROPERTY() USoundAttenuation* CueAttenuation;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shortcuts") bool bPowerOpen = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Shortcuts") bool bShelfOpen = false;
    FVector DecoyPosition = FVector::ZeroVector;
    float DecoyUntil = 0.f;
    float NextDecoySound = 0.f;
    FVector PowerControl, ShelfControl;
    static FVector Position(ArchiveRules::Cell C, float Z=88.f);
    static ArchiveRules::Cell CellAt(FVector P);
    void Build();
    void UseNearby(AArchivePlayer* Player);
    UFUNCTION(BlueprintPure, Category="Shortcuts") FVector GetShortcutWorldLocation(bool bPower, bool bIsOpen) const;
    UFUNCTION(BlueprintPure, Category="Shortcuts") FRotator GetShortcutWorldRotation(bool bPower, bool bIsOpen) const;
    UFUNCTION(BlueprintNativeEvent, Category="Shortcuts") void ApplyShortcutState(bool bPower, bool bIsOpen);
    virtual void ApplyShortcutState_Implementation(bool bPower, bool bIsOpen);
    FString InteractionPrompt(const AArchivePlayer* Player) const;
    bool ClearSight(FVector A, FVector B, const AActor* Ignore=nullptr) const;
    void PlayCue(const TCHAR* Asset, FVector Location, float Volume=0.4f);
private:
    bool bExitLit = false;
    void Label(const FString& Text, FVector P, FRotator Rotation, FColor Color, float Size=25.f);
    void Light(FVector P, FLinearColor Color, float Intensity);
    bool DoorOccupied(ArchiveRules::Cell Door) const;
};

UENUM(BlueprintType)
enum class ECuratorState : uint8 { Patrol, Investigate, Chase, Search, Stunned };

UCLASS()
class ECHOESOFTHEARCHIVE_API AArchiveCurator : public AActor
{
    GENERATED_BODY()
public:
    AArchiveCurator();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    UPROPERTY(BlueprintReadOnly) ECuratorState State = ECuratorState::Patrol;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance") float PatrolSpeed = 225.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Balance") float ChaseSpeed = 390.f;
    float StunUntil = 0.f;
    float SenseAt = 0.f;
    float MemoryUntil = 0.f;
    FVector TargetPosition;
    FVector Waypoint;
    bool bHasWaypoint = false;
    int32 PatrolIndex = 0;
    bool bSeesPlayer = false;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Maxwell") UStaticMeshComponent* Body;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Maxwell") UAudioComponent* ThemeAudio;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Maxwell") UPointLightComponent* Glow;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Maxwell", meta=(ClampMin="0", ClampMax="35")) float SwayDegrees = 12.f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Maxwell", meta=(ClampMin="1")) float ThemeBPM = 120.f;
    UFUNCTION(BlueprintPure, Category="Maxwell") bool ShouldAnimateSway() const;
    void Stun(float Seconds);
    void StopTheme();
    FString StateName() const;
private:
    void Sense(AArchiveGameMode* GM, AArchivePlayer* Player);
};

UCLASS()
class ECHOESOFTHEARCHIVE_API AArchiveHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
