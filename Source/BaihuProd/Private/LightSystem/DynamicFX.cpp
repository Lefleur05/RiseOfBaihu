#include "LightSystem/DynamicFX.h"

/// <summary>
/// Constructor
/// </summary>
ADynamicFX::ADynamicFX()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	dayNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("DayFX");
	nightNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("NightFX");

	dayNiagaraComponent->SetupAttachment(RootComponent);
	nightNiagaraComponent->SetupAttachment(RootComponent);

	dayNiagaraComponent->SetAutoActivate(false);
	nightNiagaraComponent->SetAutoActivate(false);
}

/// <summary>
/// Called to switch to night mode
/// </summary>
void ADynamicFX::GoNightMode()
{
	if (dayNiagaraComponent)
		dayNiagaraComponent->SetVisibility(false);
	if (nightNiagaraComponent)
		nightNiagaraComponent->SetVisibility(true);
}

/// <summary>
/// Called to switch to day mode
/// </summary>
void ADynamicFX::GoDayMode()
{
	if (dayNiagaraComponent)
		dayNiagaraComponent->SetVisibility(true);
	if (nightNiagaraComponent)
		nightNiagaraComponent->SetVisibility(false);
}

/// <summary>
/// BeginPlay
/// </summary>
void ADynamicFX::BeginPlay()
{
	Super::BeginPlay();
	GoDayMode();
}

/// <summary>
/// Switch between day and night mode
/// </summary>
void ADynamicFX::SetLightMode(const bool& _isNight)
{
	if (_isNight)
		GoNightMode();
	else
		GoDayMode();
}
