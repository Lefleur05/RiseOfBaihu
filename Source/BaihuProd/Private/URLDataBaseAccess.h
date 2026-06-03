#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "HTTP.h"
#include "HttpModule.h"
#include "URLDataBaseAccess.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FResponseDelegate, FString, _data);

UCLASS()
class UURLDataBaseAccess : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable) FResponseDelegate onResponse;
	UPROPERTY() FString url = "";

	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true")) static UURLDataBaseAccess* HttpRequest(const FString _url);

	virtual void Activate() override;

	void GotResult(FHttpRequestPtr _request, FHttpResponsePtr _response, bool _success);
};
