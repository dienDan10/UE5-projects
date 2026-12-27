#include "GameLogStarter.h"

#include "GameLog.h"

void UGameLogStarter::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// Hardcoded for now. Later, fill these from your game config.
	FGameLogSettings Settings;
	Settings.bWriteFile = true;
	Settings.bShowConsole = true;
	Settings.Folder = TEXT("Logs");
	Settings.FileName = TEXT("Game.log");
	Settings.KeepDays = 14;
	// Settings.Categories = { TEXT("LogTemp"), TEXT("LogTower") };

	FGameLog::Start(Settings);

	GAME_LOG(LogTemp, Display, TEXT("Hello from GameLog, KeepDays = %d"), Settings.KeepDays);
	GAME_LOG(LogTemp, Warning, TEXT("This is a test warning"));
}

void UGameLogStarter::Deinitialize()
{
	FGameLog::Stop();

	Super::Deinitialize();
}
