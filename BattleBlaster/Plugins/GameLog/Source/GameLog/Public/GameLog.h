#pragma once

#include "CoreMinimal.h"

struct FGameLogSettings
{
	bool bWriteFile = true;

	// Opens the engine's console window. Ignored in the Editor, which has the Output Log.
	bool bShowConsole = false;

	// Relative paths are placed under the project's Saved folder. Absolute paths also work.
	FString Folder = TEXT("Logs");
	FString FileName = TEXT("Game.log");

	// Date folders older than this are deleted on Start. 0 keeps everything.
	int32 KeepDays = 14;

	// Empty: write every category, engine included.
	// Filled: write these categories in full, plus warnings and errors from all others.
	TArray<FName> Categories;
};

// Call Start and Stop from the game thread.
class FGameLog
{
public:
	static GAMELOG_API void Start(const FGameLogSettings& Settings);
	static GAMELOG_API void Stop();
};

// UE_LOG with the function name and line number added to the message.
#define GAME_LOG(Category, Verbosity, Format, ...) \
	UE_LOG(Category, Verbosity, TEXT("[%s:%d] ") Format, \
		ANSI_TO_TCHAR(__FUNCTION__), __LINE__, ##__VA_ARGS__)
