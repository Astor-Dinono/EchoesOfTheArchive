#pragma once

#include "CoreMinimal.h"
#include "ArchiveGame.h"
#include "Blueprint/UserWidget.h"
#include "ArchiveCourseUI.generated.h"

class UBorder;
class UButton;
class UProgressBar;
class UTextBlock;

UCLASS(Abstract)
class ECHOESOFTHEARCHIVE_API UArchiveHUDWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="HUD")
    void RefreshHUDFromGame();
protected:
    UPROPERTY(meta=(BindWidget)) UTextBlock* ScoreCoinsText;
    UPROPERTY(meta=(BindWidget)) UTextBlock* ShardsText;
    UPROPERTY(meta=(BindWidget)) UTextBlock* ObjectiveText;
    UPROPERTY(meta=(BindWidget)) UTextBlock* FlashlightText;
    UPROPERTY(meta=(BindWidget)) UTextBlock* MaxwellStatusText;
    UPROPERTY(meta=(BindWidget)) UTextBlock* DecoyText;
    UPROPERTY(meta=(BindWidget)) UTextBlock* PulseText;
    UPROPERTY(meta=(BindWidget)) UTextBlock* InteractPromptText;
    UPROPERTY(meta=(BindWidget)) UBorder* NoticePanel;
    UPROPERTY(meta=(BindWidget)) UTextBlock* NoticeText;
    UPROPERTY(meta=(BindWidget)) UProgressBar* StaminaBar;
};

UCLASS(Abstract)
class ECHOESOFTHEARCHIVE_API UArchiveResultWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    void SetResult(bool bWon, int32 Score, int32 Shards);
protected:
    UPROPERTY(meta=(BindWidget)) UTextBlock* ResultTitle;
    UPROPERTY(meta=(BindWidget)) UTextBlock* ResultSummary;
    UPROPERTY(meta=(BindWidget)) UTextBlock* ResultHint;
    UPROPERTY(BlueprintReadOnly, Category="Result", meta=(BindWidget)) UButton* RetryButton;
    UPROPERTY(BlueprintReadOnly, Category="Result", meta=(BindWidgetOptional)) UButton* MainMenuButton;
    UFUNCTION(BlueprintCallable, Category="Result") void RetryRun();
};

UCLASS()
class ECHOESOFTHEARCHIVE_API AArchiveCourseHUD : public AArchiveHUD
{
    GENERATED_BODY()
public:
    AArchiveCourseHUD();
    virtual void DrawHUD() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    UPROPERTY(BlueprintReadWrite, Transient, Category="HUD") UArchiveHUDWidget* ActiveHUDWidget = nullptr;
protected:
    UPROPERTY(EditDefaultsOnly, Category="Result") TSubclassOf<UArchiveResultWidget> ResultClass;
    UPROPERTY(Transient) UArchiveResultWidget* ResultWidget = nullptr;
};
