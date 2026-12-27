#include "GameLog.h"

#include "HAL/FileManager.h"
#include "Misc/DateTime.h"
#include "Misc/Guid.h"
#include "Misc/OutputDeviceConsole.h"
#include "Misc/OutputDeviceFile.h"
#include "Misc/OutputDeviceRedirector.h"
#include "Misc/Paths.h"
#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogGameLog, Log, All);

// The engine's file device already writes to disk on its own thread.
// This class only adds the category filter.
class FSessionLogFile : public FOutputDeviceFile
{
public:
	FSessionLogFile(const TCHAR* Path, const TArray<FName>& InCategories)
		: FOutputDeviceFile(Path, /*bDisableBackup*/ true)
		, Categories(InCategories)
	{
	}

	virtual void Serialize(const TCHAR* Data, ELogVerbosity::Type Verbosity, const FName& Category, const double Time) override
	{
		if (ShouldWrite(Verbosity, Category))
		{
			FOutputDeviceFile::Serialize(Data, Verbosity, Category, Time);
		}
	}

	virtual void Serialize(const TCHAR* Data, ELogVerbosity::Type Verbosity, const FName& Category) override
	{
		if (ShouldWrite(Verbosity, Category))
		{
			FOutputDeviceFile::Serialize(Data, Verbosity, Category);
		}
	}

private:
	// Can run on any thread. Categories never changes after construction, so no lock is needed.
	bool ShouldWrite(ELogVerbosity::Type Verbosity, const FName& Category) const
	{
		// Lower values are more severe: Fatal = 1, Error = 2, Warning = 3.
		return Categories.IsEmpty()
			|| Verbosity <= ELogVerbosity::Warning
			|| Categories.Contains(Category);
	}

	const TArray<FName> Categories;
};

static TUniquePtr<FSessionLogFile> SessionFile;

static void DeleteOldDateFolders(const FString& RootFolder, int32 KeepDays)
{
	if (KeepDays <= 0)
	{
		return;
	}

	TArray<FString> FolderNames;
	IFileManager::Get().FindFiles(FolderNames, *(RootFolder / TEXT("*")), /*Files*/ false, /*Directories*/ true);

	const FDateTime OldestToKeep = FDateTime::Today() - FTimespan::FromDays(KeepDays);
	for (const FString& Name : FolderNames)
	{
		// Only touch folders named like 2026-12-27.
		FDateTime FolderDate;
		if (Name.Len() == 10
			&& FDateTime::ParseIso8601(*Name, FolderDate)
			&& FolderDate < OldestToKeep)
		{
			IFileManager::Get().DeleteDirectory(*(RootFolder / Name), /*RequireExists*/ false, /*Tree*/ true);
		}
	}
}

void FGameLog::Start(const FGameLogSettings& Settings)
{
	if (SessionFile.IsValid() || GLog == nullptr)
	{
		return;
	}

	if (Settings.bShowConsole && !GIsEditor && GLogConsole != nullptr)
	{
		GLogConsole->Show(true);
	}

	if (!Settings.bWriteFile)
	{
		return;
	}

	const FString RootFolder = FPaths::ConvertRelativePathToFull(
		FPaths::IsRelative(Settings.Folder) ? FPaths::ProjectSavedDir() / Settings.Folder : Settings.Folder);

	DeleteOldDateFolders(RootFolder, Settings.KeepDays);

	// <Root>/2026-12-27/Session_21-05-33_7F3A2C/Game.log
	const FDateTime Now = FDateTime::Now();
	const FString ShortId = FGuid::NewGuid().ToString().Left(6);
	const FString SessionFolder = RootFolder
		/ Now.ToString(TEXT("%Y-%m-%d"))
		/ FString::Printf(TEXT("Session_%s_%s"), *Now.ToString(TEXT("%H-%M-%S")), *ShortId);

	if (!IFileManager::Get().MakeDirectory(*SessionFolder, /*Tree*/ true))
	{
		UE_LOG(LogGameLog, Error, TEXT("Cannot create log folder: %s"), *SessionFolder);
		return;
	}

	const FString FilePath = SessionFolder / Settings.FileName;
	SessionFile = MakeUnique<FSessionLogFile>(*FilePath, Settings.Categories);
	GLog->AddOutputDevice(SessionFile.Get());

	UE_LOG(LogGameLog, Display, TEXT("Session log: %s"), *FilePath);
}

void FGameLog::Stop()
{
	if (!SessionFile.IsValid())
	{
		return;
	}

	if (GLog != nullptr)
	{
		// Deliver lines still buffered by other threads before detaching the file.
		GLog->Flush();
		GLog->RemoveOutputDevice(SessionFile.Get());
	}

	// The destructor writes what is left and closes the file.
	SessionFile.Reset();
}

class FGameLogModule : public IModuleInterface
{
public:
	virtual void ShutdownModule() override
	{
		FGameLog::Stop();
	}
};

IMPLEMENT_MODULE(FGameLogModule, GameLog)
