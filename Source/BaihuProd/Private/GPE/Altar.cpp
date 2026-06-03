#include "GPE/Altar.h"
#include "utility.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include <Kismet/GameplayStatics.h>
#include "Engine/World.h"
#include "TimerManager.h"
#include "Player/PlayerCharacter.h"

AAltar::AAltar()
{
    PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    mesh->SetupAttachment(RootComponent);

    mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);

    propulsionStrength = 1000.0f;
    height = 400.0f;
    intangibilityDuration = 1.5f;
    retryInterval = 0.2f;
}

//Overlap to launch the player , trigger a node and give him the intangibility material
void AAltar::NotifyActorBeginOverlap(AActor* OtherActor)
{
    CAST(APlayerCharacter, _target, OtherActor);
    if (!_target) return;
    if (_target->GetAltarMode()) return;
    targetReference = _target;
    if (targetReference->GetMesh() /*&& playerMaterial0 == nullptr && playerMaterial1 == nullptr*/)
    {
        /*playerMaterial0 = targetReference->GetMesh()->GetMaterial(0);
        playerMaterial1 = targetReference->GetMesh()->GetMaterial(1);*/

        int _materialCount = targetReference->GetMesh()->GetNumMaterials();

        for (int i = 0; i < _materialCount; i++)
        {
            UMaterialInterface* _mat = targetReference->GetMesh()->GetMaterial(i);
            allMaterials.Add(_mat);
            
        }
    }
    SetIntangibilityMaterial();
    velocity = targetReference->GetVelocity();
    LaunchTarget();

    if (IsValid(nodeToTrigger))
        nodeToTrigger->Trigger();
}

//Launch the character and give him intangibility
void AAltar::LaunchTarget()
{
    if (!targetReference) return;

    // Forward direction to launch the character
    FVector _forward = targetReference->GetActorForwardVector();
    _forward.Z = 0;
    _forward.Normalize();
    _forward = _forward * propulsionStrength;
    _forward.Z = height;

    targetReference->LaunchCharacter(_forward, true, true);

    SetCharacterSettings(true);

    GetWorldTimerManager().ClearTimer(revertTimerHandle);
    GetWorldTimerManager().ClearTimer(retryTimerHandle);

    GetWorldTimerManager().SetTimer(revertTimerHandle, this, &AAltar::AttemptRevertTangibility, intangibilityDuration, false);
}

//Give player intangibility or reset his collisions
void AAltar::SetCharacterSettings(bool _isIntangible)
{
    if (!targetReference) return;

    CAST(APlayerCharacter, _player, targetReference);

    UCapsuleComponent* _capsule = _player->GetCapsuleComponent();
    if (!_capsule) return;

    if (_player) _player->GetPlayerMovement()->SetCanRebondCollision(!_isIntangible);

    if (_isIntangible)
    {
        _capsule->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECollisionResponse::ECR_Ignore);
        if (_player) _player->SetAltarMode(true);
    }
    else
    {
        _capsule->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECollisionResponse::ECR_Block);
        if (_player) _player->SetAltarMode(false);
    }
}

// Set material for the intangibility
void AAltar::SetIntangibilityMaterial()
{
    if (targetReference->GetMesh() && translucentMaterial)
    {
        /*targetReference->GetMesh()->SetMaterial(0, translucentMaterial);
        targetReference->GetMesh()->SetMaterial(1, translucentMaterial);*/

        int _materialCount = targetReference->GetMesh()->GetNumMaterials();
        //LOG(FString::FromInt(_materialCount));

        for (int i = 0; i < _materialCount; i++)
        {
            targetReference->GetMesh()->SetMaterial(i, translucentMaterial);
            //LOG("a");
        }

        /*TArray<USkeletalMeshComponent*> _meshes;
        targetReference->GetComponents<USkeletalMeshComponent>(_meshes);

        for (USkeletalMeshComponent* _mesh : _meshes)
        {
            if (!_mesh)
                continue;
            
            int _materialCount = _mesh->GetNumMaterials();
            for (int i = 0; i < _materialCount; i++)
            {
                _mesh->SetMaterial(i, translucentMaterial);
            }
        }*/
    }
    /*CAST(APlayerCharacter, _player, targetReference);
    if (_player) _player->SetAltarMode(true);*/
}

// Reset the material of the player
void AAltar::ResetMaterial()
{
    if (!targetReference) return;

    /*CAST(APlayerCharacter, _player, targetReference);
    if (_player) _player->SetAltarMode(false);*/

    if (!targetReference->GetMesh()) return;

    /*if (playerMaterial0)
        targetReference->GetMesh()->SetMaterial(0, playerMaterial0);
    if (playerMaterial1)
        targetReference->GetMesh()->SetMaterial(1, playerMaterial1);
    playerMaterial0 = nullptr;
    playerMaterial1 = nullptr;*/

    int _materialCount = targetReference->GetMesh()->GetNumMaterials();

    for (int i = 0; i < _materialCount; i++)
    {
        targetReference->GetMesh()->SetMaterial(i, allMaterials[i]);
    }
    allMaterials.Empty();
}

// Check if the player capsule is currently colliding with blocking geometry
bool AAltar::IsCharacterStuck() const
{
    if (!targetReference) return false;
    UCapsuleComponent* _capsule = targetReference->GetCapsuleComponent();
    if (!_capsule) return false;

    FVector _location = targetReference->GetActorLocation();
    float _radius = _capsule->GetScaledCapsuleRadius();
    float _halfHeight = _capsule->GetScaledCapsuleHalfHeight();

    // Performs an overlap test using the Altar collision channel.
    // Returns true if the current capsule position is colliding with something.
    return GetWorld()->OverlapBlockingTestByChannel(_location, FQuat::Identity, ECC_GameTraceChannel1, FCollisionShape::MakeCapsule(_radius, _halfHeight));
}

//Try to restore the player's normal collision state
// if the player is stuck, attempt different strategies to free them
void AAltar::AttemptRevertTangibility()
{
    if (/*!IsValid(this) ||*/ !IsValid(GetWorld()))
    {
        //UKSL::PrintString(this, "Invalid");
        SetCharacterSettings(false);
        ResetMaterial();
        return;
    }
    if (!targetReference)
    {
        //UKSL::PrintString(this, "No Target");
        // Clear Timer
        GetWorldTimerManager().ClearTimer(revertTimerHandle);
        GetWorldTimerManager().ClearTimer(retryTimerHandle);
        return;
    }

    UCapsuleComponent* _capsule = targetReference->GetCapsuleComponent();
    if (!_capsule) return;

    // If the player is not stuck -> revert tangibility
    if (!IsCharacterStuck())
    {
        UKSL::PrintString(this, "Not Stuck");
        SetCharacterSettings(false);
        ResetMaterial();

        FTimerManager& _tm = GetWorldTimerManager();

        if (_tm.TimerExists(revertTimerHandle))
        {
            _tm.ClearTimer(revertTimerHandle);
        }
        if (_tm.TimerExists(retryTimerHandle))
        {
            _tm.ClearTimer(retryTimerHandle);
        }
        return;
    }

    // If the player is stuck -> first try pushing the player out normally
    if (PushCharacterOut(targetReference))
    {
        //UKSL::PrintString(this, "Stuck1");
        SetCharacterSettings(false);
        ResetMaterial();

        GetWorldTimerManager().ClearTimer(revertTimerHandle);
        GetWorldTimerManager().ClearTimer(retryTimerHandle);
        return;
    }

    // If normal push failed -> fully disable the capsule collision
    _capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    FVector _safeSpot;
    // Try to find a free location around the player
    if (FindGuaranteedSafeLocation(targetReference, _safeSpot))
    {
        //UKSL::PrintString(this, "Stuck2");
        // Teleport the character to the safe location
        targetReference->SetActorLocation(_safeSpot, false, nullptr, ETeleportType::TeleportPhysics);

        SetCharacterSettings(false);
        ResetMaterial();
    }
    else
    {
        //UKSL::PrintString(this, "Stuck3");
        // As last try, move the player upward above obstacles
        FVector _up = targetReference->GetActorLocation() + FVector(0, 0, 300.0f);
        targetReference->SetActorLocation(_up, false, nullptr, ETeleportType::TeleportPhysics);

        SetCharacterSettings(false);
        ResetMaterial();
    }

    //Clear timer
    GetWorldTimerManager().ClearTimer(revertTimerHandle);
    GetWorldTimerManager().ClearTimer(retryTimerHandle);

}

//Attempt to push the player outward
//return true if a valid non blocking position was found
bool AAltar::PushCharacterOut(ACharacter* _actorToPush)
{
    if (!_actorToPush)
        return false;

    UCapsuleComponent* _capsule = _actorToPush->GetCapsuleComponent();
    if (!_capsule)
        return false;

    const float _step = 10.0f; // distance increment per test
    const float _maxDistance = 500.0f; // max search radius
    const int _angleSteps = 36; // 360° => 36 * 10 = 10 increments

    const float _radius = _capsule->GetScaledCapsuleRadius();
    const float _halfHeight = _capsule->GetScaledCapsuleHalfHeight();
    FVector _origin = _actorToPush->GetActorLocation();

    float _bestDistance = FLT_MAX;
    FVector _bestLocation = FVector::ZeroVector;
    bool _found = false;

    // Check 360° around the character
    for (int i = 0; i < _angleSteps; ++i)
    {
        float _angle = FMath::DegreesToRadians(i * (360.0f / _angleSteps));
        FVector _dir = FVector(FMath::Cos(_angle), FMath::Sin(_angle), 0).GetSafeNormal();

        // Move outward along the direction
        for (float _dist = _step; _dist <= _maxDistance; _dist += _step)
        {
            FVector _testPos = _origin + _dir * _dist;

            // Test => Overlap the new potential position
            bool _blocked = GetWorld()->OverlapBlockingTestByChannel(_testPos, FQuat::Identity, ECC_GameTraceChannel1, FCollisionShape::MakeCapsule(_radius, _halfHeight));

            // If Free -> this direction is valid
            if (!_blocked)
            {
                // Keep the nearest available location
                if (_dist < _bestDistance)
                {
                    _bestDistance = _dist;
                    _bestLocation = _testPos;
                    _found = true;
                }
                break; 
            }
        }
    }

    // If a valid spot was found -> Teleport player
    if (_found)
    {
        _actorToPush->SetActorLocation(_bestLocation, false, nullptr, ETeleportType::TeleportPhysics);
        return true;
    }

    // Move player upward as last ressort
    FVector _fallback = _origin + FVector(0, 0, 200.0f);

    bool _blockedUp = GetWorld()->OverlapBlockingTestByChannel(_fallback, FQuat::Identity, ECC_GameTraceChannel1, FCollisionShape::MakeCapsule(_radius, _halfHeight));

    if (!_blockedUp)
    {
        _actorToPush->SetActorLocation(_fallback, false, nullptr, ETeleportType::TeleportPhysics);
        return true;
    }

    return false;
}

// Scan 360° around the player to find any location in the world
// Where the capsule can stand without colliding -> Spot find(as long as the player is not fully enclosed)
bool AAltar::FindGuaranteedSafeLocation(ACharacter* _character, FVector& _outLocation)
{
    if (!_character) return false;

    UCapsuleComponent* _capsule = _character->GetCapsuleComponent();
    if (!_capsule) return false;

    float _radius = _capsule->GetScaledCapsuleRadius();
    float _halfHeight = _capsule->GetScaledCapsuleHalfHeight();
    FVector _origin = _character->GetActorLocation();

    const float _step = 20.0f;
    const float _maxDistance = 600.0f;
    const int _angleSteps = 36;

    // Search radially outward around the player
    for (int i = 0; i < _angleSteps; i++)
    {
        float _angle = FMath::DegreesToRadians(i * (360.0f / _angleSteps));
        FVector _dir = FVector(FMath::Cos(_angle), FMath::Sin(_angle), 0).GetSafeNormal();

        for (float _dist = _step; _dist <= _maxDistance; _dist += _step)
        {
            FVector _testPos = _origin + _dir * _dist;

            // Use world static
            bool _blocked = GetWorld()->OverlapBlockingTestByChannel(_testPos, FQuat::Identity, ECC_WorldStatic, FCollisionShape::MakeCapsule(_radius, _halfHeight));

            // first valid free location around
            if (!_blocked)
            {
                _outLocation = _testPos;
                return true;
            }
        }
    }

    return false;
}

