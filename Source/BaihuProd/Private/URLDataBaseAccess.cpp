#include "URLDataBaseAccess.h"
#include "HTTP.h"
#include "HttpModule.h"
#include "GenericPlatform/GenericPlatformHttp.h"

/// <summary>
/// This is the blueprint node, used to call a new http request
/// </summary>
UURLDataBaseAccess* UURLDataBaseAccess::HttpRequest(const FString _url)
{
	TObjectPtr<UURLDataBaseAccess> _newRequest = NewObject<UURLDataBaseAccess>();
	_newRequest->url = _url;
	return _newRequest;
}

/// <summary>
/// Setting up the code when the node is activated
/// </summary>
void UURLDataBaseAccess::Activate()
{
	Super::Activate();
	FHttpModule* _http = &FHttpModule::Get();
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> _request = _http->CreateRequest();

	_request->OnProcessRequestComplete().BindUObject(this, &UURLDataBaseAccess::GotResult);
	_request->SetURL(url);
	_request->SetVerb("GET");
	_request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	_request->ProcessRequest();
}

/// <summary>
/// Called when the http request returned, broadcasting the result to the blueprint node
/// </summary>
void UURLDataBaseAccess::GotResult(FHttpRequestPtr _request, FHttpResponsePtr _response, bool _success)
{
	if (!_response.IsValid() || !_request.IsValid())
		return;
	onResponse.Broadcast(_response->GetContentAsString());
	RemoveFromRoot();
}
