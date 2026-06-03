#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SaveFileUtility.generated.h"

UCLASS()
class USaveFileUtility : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Save Files") static void ListSaveFiles(const FString& _folderPath, TArray<FString>& _outSaveFiles);
	UFUNCTION(BlueprintCallable, Category = "Save Files") static void ListFolders(const FString& _folderPath, TArray<FString>& _outFoldersNames);
	UFUNCTION(BlueprintCallable, Category = "Save Files") static bool DeleteFolder(const FString& _folderPath);
	UFUNCTION(BlueprintCallable, Category = "Save Files") static bool DoesFolderExists(const FString& _folderPath);
};
