#include "LightSystem/DynamicGodRay.h"

/// <summary>
/// Constructor
/// </summary>
ADynamicGodRay::ADynamicGodRay()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	dayMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("DayMesh");
	nightMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("NightMesh");

	dayMeshComponent->SetupAttachment(RootComponent);
	nightMeshComponent->SetupAttachment(RootComponent);
}

/// <summary>
/// Update material when properties inside unreal changed
/// </summary>
#if WITH_EDITOR
void ADynamicGodRay::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	SetUseMaterial();
}
#endif

/// <summary>
/// Called to switch to night mode
/// </summary>
void ADynamicGodRay::GoNightMode()
{
	if (dayMeshComponent)
		dayMeshComponent->SetVisibility(false);
	if (nightMeshComponent)
		nightMeshComponent->SetVisibility(true);
}

/// <summary>
/// Called to switch to day mode
/// </summary>
void ADynamicGodRay::GoDayMode()
{
	if (dayMeshComponent)
		dayMeshComponent->SetVisibility(true);
	if (nightMeshComponent)
		nightMeshComponent->SetVisibility(false);
}

/// <summary>
/// Update material properties
/// </summary>
void ADynamicGodRay::UpdateMaterial()
{
	if (!dynMat)
		dynMat = UMaterialInstanceDynamic::Create(baseMaterial, this);
	if (dynMat)
	{
		dynMat->SetVectorParameterValue(TEXT("Color"), color);
		dynMat->SetScalarParameterValue(TEXT("Opacity"), opacity);
		dynMat->SetScalarParameterValue(TEXT("NearFadeDistance"), nearFadeDistance);
		dynMat->SetScalarParameterValue(TEXT("PanningSpeed"), panningSpeed);
		dynMat->SetScalarParameterValue(TEXT("TextureContrast"), textureContrast);
		dynMat->SetScalarParameterValue(TEXT("TextureScaleX"), textureScaleX);
		dynMat->SetScalarParameterValue(TEXT("TextureScaleY"), textureScaleY);
		dayMeshComponent->SetMaterial(0, dynMat);
		nightMeshComponent->SetMaterial(0, dynMat);
	}
}

/// <summary>
/// Setting parameters for the material
/// </summary>
void ADynamicGodRay::SetParameters(const float& _opacity, const float& _nearFadeDistance, const float& _panningSpeed, const float& _textureContrast, const float& _textureScaleX, const float& _textureScaleY, const FLinearColor& _color)
{
	opacity = _opacity;
	nearFadeDistance = _nearFadeDistance;
	panningSpeed = _panningSpeed;
	textureContrast = _textureContrast;
	textureScaleX = _textureScaleX;
	textureScaleY = _textureScaleY;
	color = _color;
}

/// <summary>
/// BeginPlay
/// </summary>
void ADynamicGodRay::BeginPlay()
{
	Super::BeginPlay();
	SetUseMaterial();
	GoDayMode();
}

/// <summary>
/// Switch between day and night mode
/// </summary>
void ADynamicGodRay::SetLightMode(const bool& _isNight)
{
	if (_isNight)
		GoNightMode();
	else
		GoDayMode();
}

/// <summary>
/// Setting up the material
/// </summary>
void ADynamicGodRay::SetUseMaterial()
{
	if (!useCustomMaterial)
		UpdateMaterial();
	else
		SetDynMaterial();
}

/// <summary>
/// Creating the dynamic material instance
/// </summary>
void ADynamicGodRay::SetDynMaterial()
{
	dynMat = UMaterialInstanceDynamic::Create(baseMaterial, this);
	dayMeshComponent->SetMaterial(0, dynMat);
	nightMeshComponent->SetMaterial(0, dynMat);
}

