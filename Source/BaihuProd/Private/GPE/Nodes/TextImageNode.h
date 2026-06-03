#pragma once

#include "CoreMinimal.h"
#include "GPE/Nodes/BaseNode.h"
#include <Widget/NodeWidget.h>
#include "TextImageNode.generated.h"

UCLASS()
class ATextImageNode : public ABaseNode
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "his is important, you can use either ROB_UW_ImageNode or ROB_UW_TextNode, this will define whether the node will use Text or Texture next"))
	TSubclassOf<UNodeWidget> widgetToCreate = nullptr;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "This will be used if the widget is ROB_UW_TextNode, it’s the text that will be shown on the player’s screen"))
	FText text;
	UPROPERTY(EditAnywhere, Category = "Settings", meta = (ToolTip = "This will be used if the widget is ROB_UW_ImageNode, it’s the image that will be shown on the player’s screen"))
	TObjectPtr<UTexture2D> texture = nullptr;

public:
	virtual void Trigger() override;
	
};
