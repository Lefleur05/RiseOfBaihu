// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include "RefillDashNode.generated.h"

UCLASS()
class ARefillDashNode : public ABaseNode
{
	GENERATED_BODY()
	
public:	
	ARefillDashNode();
	virtual void Trigger() override;

};
