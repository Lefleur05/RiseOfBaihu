// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAsset/RouteParameters.h"
#include <UObject/SavePackage.h>
#include<Utility.h>
#if WITH_EDITOR
#include "Editor.h"
#include <FileHelpers.h>
#endif

//void URouteParameters::PostEditChangeProperty(FPropertyChangedEvent& _PropertyChangedEvent)
//{
//	Super::PostEditChangeProperty(_PropertyChangedEvent);
//	Modify();
//	MarkPackageDirty();
//	LOG_CUSTOM("Edit", Blue);
//	
//}
void URouteParameters::MarkDirty()
{
	
	Modify();
	MarkPackageDirty();
	LOG_CUSTOM("Edit", Blue);
	
}

