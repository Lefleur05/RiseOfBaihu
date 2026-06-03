#include "Player/Component/LifeComponent.h"
#include <Utility.h>
#include "Player/PlayerCharacter.h"
#include "Player/Component/ShieldComponent.h"
#include <NiagaraFunctionLibrary.h>
#include "NiagaraComponent.h"

ULifeComponent::ULifeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void ULifeComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();
}

void ULifeComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	CLEAR_TIMER(invulnerabilityTimer);
	CLEAR_TIMER(respawnTimer);
}


// Called every frame
void ULifeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!dataAsset)
		FRAME_LOG_CUSTOM("Missing DataAsset", Red);
	//UpdateLifeUIMaterial();
}

void ULifeComponent::Init()
{
	character = Cast<APlayerCharacter>(OWNER);
	if (character)
		shieldComponent = character->GetShieldComponent();
	UpdateLifeUIMaterial();
}

void ULifeComponent::AddLife(const int _damage)
{
	if (_damage < 0.0f)
	{
		RemoveLife(_damage * -1);
		return;
	}
	else if (_damage > 0.0f && life< maxLife)
	{
		HealingFX();
	}

	if (life >= maxLife)return;
	life += _damage;
	life = life > maxLife ? maxLife : life;
	UpdateLifeUIMaterial();
}

void ULifeComponent::RemoveLife(const int _damage)
{
	if (!canBeDamaged || life <= 0.0f) return;
	if (shieldComponent && shieldComponent->GetInShield())return;
	life -= _damage;
	UpdateLifeUIMaterial();
	onHit.Broadcast();
	if (life <= 0.0f)
	{

		Dead();
		return;
	}

	ActiveInvulnerability();
}

void ULifeComponent::IncreaseMaxLife(const int _newValue)
{
	maxLife += _newValue;
	UpdateLifeUIMaterial();
}

void ULifeComponent::LifeRefill()
{
	if (life == maxLife)return;
	life = maxLife;
	HealingFX();
	onHealing.Broadcast();
	//LOG("Lafe + maxLife = " + FString::SanitizeFloat(life) + " + " + FString::SanitizeFloat(maxLife));
	UpdateLifeUIMaterial();
}

void ULifeComponent::ActiveInvulnerability()
{
	if (!dataAsset)return;
	canBeDamaged = false;
	TIMER(OWNER, invulnerabilityTimer, { canBeDamaged = true; }, dataAsset->delayOfInvulnerability);
}

void ULifeComponent::Dead()
{
	onDead.Broadcast();
	character->DisablePlayerInput();

	if (!dataAsset)return;
	TIMER(WORLD, respawnTimer, Respawn(), dataAsset->timeRespawn);

	// { SIMULATION DE LA MORT }
	// Desactiver Input (laisser seuelement la rotation de la camera ? ) 
	// Focus UI Viewport
	// Animation Death of Tiger  
	// { SIMULATION DE LA MORT } => call OnDeath
	// 
	// Afficher Menu Restart ? 
	// Charger la derniere sauvergarde 
}

void ULifeComponent::UpdateLifeUIMaterial()
{
	if (!dataAsset)return;
	if (!character)return;
	TObjectPtr<USkeletalMeshComponent> _mesh = character->GetMesh();
	if (!_mesh)return;

	/*
	TObjectPtr<UMaterialInterface> _material = _mesh->GetMaterial(1.0f);
	if (!_material) return;
	LOG_CUSTOM(" 4 UpdateLifeUIMaterial _material", FColor::Emerald);
	dynamicMaterial = UMaterialInstanceDynamic::Create(_material, this);
	if (!dynamicMaterial) return;
	LOG_CUSTOM(" 5 UpdateLifeUIMaterial dynamicMaterial", FColor::Emerald);


	if (dataAsset->lifeMaterialValue.Num() <= life)return;
	const float& _lifeProgression = dataAsset->lifeMaterialValue[life];
	dynamicMaterial->SetScalarParameterValue("HealthTransition", _lifeProgression);
	_mesh->SetMaterial(1.0f, dynamicMaterial);
	LOG_CUSTOM(" 6 UpdateLifeUIMaterial SetMaterial", FColor::Emerald);*/
	TObjectPtr<UMaterialInstanceDynamic> _dynamicMaterial = _mesh->CreateAndSetMaterialInstanceDynamic(1);
	if (_dynamicMaterial)
	{
		if (dataAsset->lifeMaterialValue.Num() <= life)return;
		const float& _lifeProgression = dataAsset->lifeMaterialValue[life];
		_dynamicMaterial->SetScalarParameterValue("HealthTransition", _lifeProgression);
	}

}

void ULifeComponent::Respawn()
{
	if (!dataAsset)return;
	LifeRefill();
	isDead = false;
	onRespawn.Broadcast();
	//character->EnablePlayerInput();
}

void ULifeComponent::DebugDamage()
{
	RemoveLife(1);
}

void ULifeComponent::HealingFX()
{
	UNiagaraFunctionLibrary::SpawnSystemAttached(healingFX, character->GetRootComponent(), "Root", FVector(0.0f), FRotator(0.0f), EAttachLocation::KeepRelativeOffset, true);
}


