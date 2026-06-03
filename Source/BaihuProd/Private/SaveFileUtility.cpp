#include "SaveFileUtility.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"

/// <summary>
/// This is used in blueprints to get a list of .sav files at a location
/// </summary>
void USaveFileUtility::ListSaveFiles(const FString& _folderPath, TArray<FString>& _outSaveFiles)
{
    IFileManager& _fileManager = IFileManager::Get();
    FString _searchPattern = _folderPath / TEXT("*.sav");
    _fileManager.FindFiles(_outSaveFiles, *_searchPattern, true, false);
}

/// <summary>
/// This is used in blueprints to get a list of folders at a location
/// </summary>
void USaveFileUtility::ListFolders(const FString& _folderPath, TArray<FString>& _outFoldersNames)
{
    IFileManager& _fileManager = IFileManager::Get();
    _fileManager.IterateDirectory(*_folderPath, [&_outFoldersNames](const TCHAR* _item, bool _isDirectory)
    {
        if (_isDirectory)
            _outFoldersNames.Add(FPaths::GetCleanFilename(_item));
        return true;
    });
}

/// <summary>
/// This is used to delete a specific folder (dangerous)
/// </summary>
bool USaveFileUtility::DeleteFolder(const FString& _folderPath)
{
    IPlatformFile& _platformFile = FPlatformFileManager::Get().GetPlatformFile();
    if (_platformFile.DirectoryExists(*_folderPath))
        return _platformFile.DeleteDirectoryRecursively(*_folderPath);
    return false;
}

/// <summary>
/// This is used to check if a specified folder exists
/// </summary>
bool USaveFileUtility::DoesFolderExists(const FString& _folderPath)
{
    return IFileManager::Get().DirectoryExists(*_folderPath);
}
