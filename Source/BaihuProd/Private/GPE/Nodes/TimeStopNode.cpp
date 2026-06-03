#include "GPE/Nodes/TimeStopNode.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include <EnhancedInputSubsystems.h>
#include "GameFramework/Character.h"
#include "Player/Component/DashComponent.h"

/// <summary>
/// Constructor
/// </summary>
ATimeStopNode::ATimeStopNode()
{
	PrimaryActorTick.bCanEverTick = true;
}

/// <summary>
/// BeginPlay
/// </summary>
void ATimeStopNode::BeginPlay()
{
	Super::BeginPlay();
	currentDilation = timeDilationFrom;
	cachedPlayerController = UGameplayStatics::GetPlayerController(this, 0);
	inputInterface = Cast<IEnhancedInputSubsystemInterface>(cachedPlayerController->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>());
}

/// <summary>
/// Tick event, change the current time dilation if needed, and check if it needs to reset if an input was pressed
/// </summary>
void ATimeStopNode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!cachedPlayerController) return;
	if (!waitingForResume) return;

	if (currentDilation != timeDilationTo)
	{
		currentDilation += (timeDilationFrom > timeDilationTo ? -1.0f : 1.0f) * timeDilationIncrementValue;
		
		// Clamp
		if ((timeDilationFrom > timeDilationTo && currentDilation < timeDilationTo)
			|| (timeDilationFrom < timeDilationTo && currentDilation > timeDilationTo))
			currentDilation = timeDilationTo;
		;
		UGameplayStatics::SetGlobalTimeDilation(this, currentDilation);

		if (currentDilation == timeDilationTo)
			StopTime();
	}

	if (resumeAction && !outKeys.IsEmpty())
	{
		bool _resumePressed = false;
		for (const FKey& _key : outKeys)
		{
			if (cachedPlayerController->WasInputKeyJustPressed(_key))
			{
				//ResumeTime();
				_resumePressed = true;
				//return;
				break;
			}
		}
		if (_resumePressed)
		{
			ResumeTime();
			return;
		}
		cachedPlayerController->FlushPressedKeys();
	}
	
}

/// <summary>
/// Called when triggered by another node, will start the transition to the target time dilation, enabling what's included in the tick event
/// </summary>
void ATimeStopNode::Trigger()
{
	if (hasBeenTrigger) return;
	if (!cachedPlayerController) return;

	waitingForResume = true;
	hasBeenTrigger = true;

	if (inputInterface && resumeAction)
	{
		outKeys = inputInterface->QueryKeysMappedToAction(resumeAction);
		//cachedPlayerController->DisableInput(cachedPlayerController);
	}
}

/// <summary>
/// This is called when the transition between the two states ended, putting the time dilation to the end parameters
/// </summary>
void ATimeStopNode::StopTime()
{
	UGameplayStatics::SetGlobalTimeDilation(this, timeDilationTo);
	cachedPlayerController->SetIgnoreMoveInput(true);
	cachedPlayerController->SetIgnoreLookInput(true);

	cachedPlayerController->FlushPressedKeys();

	if (!nodesToTriggerWhenTimeStop.IsEmpty())
	{
		for (ABaseNode* _node : nodesToTriggerWhenTimeStop)
		{
			_node->Trigger();
		}
	}
}

/// <summary>
/// This is called when the specified input is pressed, putting the time dilation to the start parameters, usually reseting the game to the default time dilation
/// </summary>
void ATimeStopNode::ResumeTime()
{
	waitingForResume = false;
	cachedPlayerController->FlushPressedKeys();
	//cachedPlayerController->EnableInput(cachedPlayerController);
	UGameplayStatics::SetGlobalTimeDilation(this, timeDilationFrom);

	cachedPlayerController->SetIgnoreMoveInput(false);
	cachedPlayerController->SetIgnoreLookInput(false);

	Super::Trigger();
}
