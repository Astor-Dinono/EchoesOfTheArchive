#include "ArchiveCourseUI.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/PackageName.h"
#include "UObject/ConstructorHelpers.h"

void UArchiveHUDWidget::RefreshHUDFromGame()
{
    UWorld* World = GetWorld();
    if (!World) return;
    AArchiveGameMode* GM = World->GetAuthGameMode<AArchiveGameMode>();
    AArchivePlayer* P = Cast<AArchivePlayer>(GetOwningPlayerPawn());
    if (!GM || !P) return;

    if (ScoreCoinsText)
        ScoreCoinsText->SetText(FText::FromString(FString::Printf(TEXT("SCORE  %03d     COINS  %02d / 60"), GM->Progress.Score, GM->Progress.Coins)));

    if (ShardsText)
        ShardsText->SetText(FText::FromString(FString::Printf(TEXT("MEMORY SHARDS  %d / 6"), GM->Progress.ShardsHeld)));

    if (ObjectiveText)
        ObjectiveText->SetText(FText::FromString(GM->Progress.ShardsHeld == 6
            ? TEXT("EXIT UNLOCKED / Return to the green pad")
            : TEXT("OBJECTIVE / Find all 6 cyan memory shards")));

    if (FlashlightText)
    {
        FlashlightText->SetText(FText::FromString(P->bLightOn
            ? TEXT("FLASHLIGHT ON / More visible")
            : TEXT("FLASHLIGHT OFF / Less visible")));
        FlashlightText->SetColorAndOpacity(FSlateColor(P->bLightOn
            ? FLinearColor(1.f, 0.76f, 0.34f)
            : FLinearColor(0.68f, 0.76f, 0.78f)));
    }

    if (MaxwellStatusText)
    {
        if (GM->Curator && FVector::Dist2D(P->GetActorLocation(), GM->Curator->GetActorLocation()) < 2000.f)
        {
            MaxwellStatusText->SetVisibility(ESlateVisibility::HitTestInvisible);
            MaxwellStatusText->SetText(FText::FromString(TEXT("MAXWELL / ") + GM->Curator->StateName()));
        }
        else
        {
            MaxwellStatusText->SetVisibility(ESlateVisibility::Collapsed);
        }
    }

    if (DecoyText)
    {
        const FString D = GM->Progress.bDecoyUnlocked
            ? FString::Printf(TEXT("[Q] DECOY  %d uses"), GM->Progress.Decoys)
            : TEXT("[Q] DECOY  Locked / 200 pts");
        DecoyText->SetText(FText::FromString(D));
    }

    if (PulseText)
    {
        const float Cooldown = FMath::Max(0.f, P->PulseReadyAt - World->GetTimeSeconds());
        const FString U = GM->Progress.bPulseUnlocked
            ? FString::Printf(TEXT("[SPACE] PULSE  %d uses / %s"), GM->Progress.Pulses,
                Cooldown > 0.f ? *FString::Printf(TEXT("%.0fs"), Cooldown) : TEXT("READY"))
            : TEXT("[SPACE] PULSE  Locked / 400 pts");
        PulseText->SetText(FText::FromString(U));
    }

    if (StaminaBar)
        StaminaBar->SetPercent(FMath::Clamp(P->Stamina / 5.f, 0.f, 1.f));

    if (InteractPromptText)
    {
        const FString Prompt = GM->Maze ? GM->Maze->InteractionPrompt(P) : FString();
        if (Prompt.IsEmpty())
        {
            InteractPromptText->SetVisibility(ESlateVisibility::Collapsed);
        }
        else
        {
            InteractPromptText->SetVisibility(ESlateVisibility::HitTestInvisible);
            InteractPromptText->SetText(FText::FromString(Prompt));
        }
    }

    const bool bShowNotice = (GM->NoticeUntil > World->GetTimeSeconds()) && !GM->Notice.IsEmpty();
    if (NoticePanel)
        NoticePanel->SetVisibility(bShowNotice ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    if (NoticeText && bShowNotice)
        NoticeText->SetText(FText::FromString(GM->Notice));
}

void UArchiveResultWidget::SetResult(bool bWon, int32 Score, int32 Shards)
{
    if (ResultTitle)
    {
        ResultTitle->SetText(FText::FromString(bWon ? TEXT("You escaped") : TEXT("The Curator caught you")));
        ResultTitle->SetColorAndOpacity(FSlateColor(bWon ? FLinearColor(0.32f, 0.89f, 0.77f) : FLinearColor(1.f, 0.58f, 0.39f)));
    }
    if (ResultSummary)
        ResultSummary->SetText(FText::FromString(FString::Printf(TEXT("%d points   /   %d of 6 memory fragments"), Score, Shards)));
    if (ResultHint)
        ResultHint->SetText(FText::FromString(bWon ? TEXT("All six fragments made it out of the archive.") : TEXT("Collect six fragments, then reach the green exit pad.")));
}

void UArchiveResultWidget::RetryRun()
{
    if (AArchivePlayer* Player = Cast<AArchivePlayer>(GetOwningPlayerPawn())) Player->RestartRun();
}

AArchiveCourseHUD::AArchiveCourseHUD()
{
    if (FPackageName::DoesPackageExist(TEXT("/Game/UI/WBP_RunResult")))
    {
        static ConstructorHelpers::FClassFinder<UArchiveResultWidget> ResultAsset(TEXT("/Game/UI/WBP_RunResult"));
        ResultClass = ResultAsset.Class;
    }
}

void AArchiveCourseHUD::DrawHUD()
{
    AArchiveGameMode* GameMode = GetWorld()->GetAuthGameMode<AArchiveGameMode>();
    APlayerController* Controller = GetOwningPlayerController();
    if (!GameMode || !Controller)
    {
        AHUD::DrawHUD();
        return;
    }
    if (GameMode->Progress.Active())
    {
        if (ActiveHUDWidget)
        {
            ActiveHUDWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
            AHUD::DrawHUD();
        }
        else
        {
            Super::DrawHUD();
        }
        return;
    }
    if (ActiveHUDWidget)
        ActiveHUDWidget->SetVisibility(ESlateVisibility::Collapsed);

    if (!ResultClass)
    {
        Super::DrawHUD();
        return;
    }
    if (!ResultWidget)
    {
        ResultWidget = CreateWidget<UArchiveResultWidget>(Controller, ResultClass);
        if (!ResultWidget)
        {
            Super::DrawHUD();
            return;
        }
        ResultWidget->SetResult(GameMode->Progress.bWon, GameMode->Progress.Score, GameMode->Progress.ShardsHeld);
        ResultWidget->AddToViewport(15);
        FInputModeGameAndUI Mode;
        Mode.SetHideCursorDuringCapture(false);
        Controller->SetInputMode(Mode);
        Controller->bShowMouseCursor = true;
    }
    AHUD::DrawHUD();
}

void AArchiveCourseHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (ActiveHUDWidget)
    {
        ActiveHUDWidget->RemoveFromParent();
        ActiveHUDWidget = nullptr;
    }
    if (ResultWidget)
    {
        ResultWidget->RemoveFromParent();
        ResultWidget = nullptr;
        if (APlayerController* Controller = GetOwningPlayerController())
        {
            Controller->SetInputMode(FInputModeGameOnly());
            Controller->bShowMouseCursor = false;
        }
    }
    Super::EndPlay(EndPlayReason);
}
