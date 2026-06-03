#include "GlobalBlueprintFunctionLibrary.h"
#include "HAL/PlatformApplicationMisc.h"
#include "ShaderPipelineCache.h"

ELastInputType UGlobalBlueprintFunctionLibrary::lastInputType = ELastInputType::Unknown;

/// <summary>
/// This is used in blueprints to get the current input type
/// </summary>
ELastInputType UGlobalBlueprintFunctionLibrary::GetLastInputType()
{
	return lastInputType;
}

/// <summary>
/// Called by blueprints, to set if the last input was keyboard or gamepad
/// </summary>
void UGlobalBlueprintFunctionLibrary::RegisterInputEvent(bool _isGamepad)
{
	lastInputType = _isGamepad ? ELastInputType::Gamepad : ELastInputType::KeyboardMouse;
}

void UGlobalBlueprintFunctionLibrary::SetToClipboard(FString _text)
{
	FPlatformApplicationMisc::ClipboardCopy(*_text);
}

int32 UGlobalBlueprintFunctionLibrary::GetRemainingShaders()
{
	return FShaderPipelineCache::NumPrecompilesRemaining();
}

void UGlobalBlueprintFunctionLibrary::CompilePSO()
{
	FShaderPipelineCache::OpenPipelineFileCache(GMaxRHIShaderPlatform);
	FShaderPipelineCache::SetBatchMode(FShaderPipelineCache::BatchMode::Fast);
}
