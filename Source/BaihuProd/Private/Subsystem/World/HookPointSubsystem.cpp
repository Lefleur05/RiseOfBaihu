// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystem/World/HookPointSubsystem.h"
#include <GPE/HookPoint.h>
#include "Utility.h"


void UHookPointSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	//LOG("[Subsystem] World BeginPlay");
}

void UHookPointSubsystem::Deinitialize()
{
	allHookPoint.Empty();
	//LOG("[Subsystem] World deinitialized");
	Super::Deinitialize();
}


/// <summary>
/// Ajoute un HookPoint donné à la liste des points d'accroche enregistrés, s'il est valide et n'est pas déjà présent.
/// </summary>
/// <param name="_point">Le HookPoint à enregistrer.</param>
void UHookPointSubsystem::RegisterPoint(TObjectPtr<AHookPoint> _point)
{
	if (!IsValid(_point))
		return;

	if (!allHookPoint.Contains(_point))
	{
		allHookPoint.Add(_point);
		//LOG("[Subsystem] Registered: " + *_point->GetName());
	}
}

/// <summary>
/// Retire un HookPoint donné de la liste des points d'accroche enregistrés, s'il est valide et s'il est présent.
/// </summary>
/// <param name="_point">Le HookPoint à désenregistrer.</param>
void UHookPointSubsystem::UnRegisterPoint(TObjectPtr<AHookPoint> _point)
{

	if (!IsValid(_point))
		return;

	if (allHookPoint.Contains(_point))
	{
		allHookPoint.Remove(_point);
		//LOG("[Subsystem] Unregistered: " + *_point->GetName());

	}
}
