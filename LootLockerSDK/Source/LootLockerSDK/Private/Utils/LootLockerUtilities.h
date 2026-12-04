// Copyright (c) 2021 LootLocker

#pragma once

#include "Dom/JsonValue.h"
#include "LootLockerHttpClient.h"
#include "LootLockerConfig.h"
#include "LootLockerGameEndpoints.h"
#include "GameAPI/LootLockerCharacterRequestHandler.h"
#include "GenericPlatform/GenericPlatformHttp.h"
#include "LootLockerUtilities.generated.h"

constexpr FLootLockerEmptyRequest LootLockerEmptyRequest;

const TMultiMap<FString,FString> EmptyQueryParams;

struct FObfuscationDetails
{
    FString key = "";
    FString replacementChar = "";
    int visibleCharsFromBeginning = 0;
    int visibleCharsFromEnd = 0;
    bool hideCharactersForShortStrings = false;

    FObfuscationDetails(const FString& Key, const FString& ReplacementChar, int VisibleCharsFromBeginning, int VisibleCharsFromEnd, bool HideCharactersForShortStrings)
        : key(Key), replacementChar(ReplacementChar), visibleCharsFromBeginning(VisibleCharsFromBeginning),
        visibleCharsFromEnd(VisibleCharsFromEnd), hideCharactersForShortStrings(HideCharactersForShortStrings)
    {
    }
};

struct UObfuscationSettings
{
    static const TArray<FObfuscationDetails> FieldsToObfuscate;
};

UCLASS()
class LOOTLOCKERSDK_API ULootLockerEnumUtils : public UObject
{
    GENERATED_BODY()
public:
    static FString GetEnum(const TCHAR* Enum, int32 EnumValue);
};

namespace LootLockerUtilities
{
    FString AppendParameterToUrl(const FString& Url, const FString& Parameter);

    template<typename T>
    static FString JsonStringWithTopLevelArrayOfObjects(const TArray<T>& ItemArray)
    {
        TArray<TSharedPtr<FJsonValue>> ItemsJsonArray;
        for (auto Item : ItemArray)
        {
            TSharedRef<FJsonObject> ItemJson = MakeShareable(new FJsonObject());
            if (FJsonObjectConverter::UStructToJsonObject(T::StaticStruct(), &Item, ItemJson, 0, 0))
            {
                ItemsJsonArray.Push(MakeShareable(new FJsonValueObject(ItemJson)));
            }
        }

        FString JsonString = "";
        const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&JsonString);
        FJsonSerializer::Serialize(ItemsJsonArray, Writer);
        return JsonString;
    }

    FString FStringFromJsonObject(const TSharedPtr<FJsonObject>& JsonObject);

    FString FStringFromJsonArray(const TArray<TSharedPtr<FJsonValue>>& JsonArray);

    TSharedPtr<FJsonObject> JsonObjectFromFString(const FString& JsonString);

	TSharedPtr<FJsonValue> JsonValueFromFString(const FString& JsonString);

    bool JsonArrayFromFString(const FString& JsonString, TArray<TSharedPtr<FJsonValue>>& JsonArrayOutput);

    FString ObfuscateJsonStringForLogging(const FString& JsonBody);

    FString ObfuscateJsonStringForLogging(const TArray<FObfuscationDetails>& ObfuscationDetails, const FString& JsonBody);

    FString ObfuscateString(const FObfuscationDetails& ObfuscationDetail, const FString& StringToObfuscate);

    /**
     * Redacts signed download URLs from a JSON body before it is logged.
     *
     * Player file responses carry a short-lived signed URL in "url". That URL is a bearer
     * credential: anyone holding it can download the file until it expires, so it must never reach
     * logs or the log UI. An object is treated as carrying a signed download URL when it has
     * "url_expires_at" or the player file marker "requires_download_link". The marker is needed
     * because the file revision payload carries a signed "url" without an expiry field. Scoping on
     * those markers leaves ordinary URLs in other responses intact.
     */
    FString RedactSignedDownloadUrlsForLogging(const FString& JsonBody);

    /**
     * Whether a request to this endpoint can return a signed download URL.
     *
     * Only the player-file endpoints mint signed URLs, so every other response can skip the
     * redaction entirely. This is a single substring check on the request URL, which keeps the
     * cost off the path every request walks.
     */
    static bool CanReturnSignedDownloadUrl(const FString& RequestUrl)
    {
        return RequestUrl.Contains(TEXT("files"));
    }

    /**
     * Whether a request to this endpoint carries a credential in its body or its answer.
     *
     * The publisher-account doors take an email and a password, and answer with a publisher session
     * token. The existing auth doors take the same kind of body and answer with a session token. All
     * of them are bearer credentials, so the request and response bodies must never reach a log line
     * or the in-editor log UI.
     */
    static bool CarriesCredential(const FString& RequestUrl)
    {
        return RequestUrl.Contains(TEXT("publisher-account/"))
            || RequestUrl.Contains(TEXT("white-label-login/"))
            || RequestUrl.Contains(TEXT("v2/session"))
            || RequestUrl.Contains(TEXT("session/"));
    }

    /**
     * Replaces the values of the credential-bearing fields in a JSON body, keeping the shape so a
     * log still shows which fields were sent.
     */
    FString RedactCredentialFieldsForLogging(const FString& JsonBody);

    static bool IsEmptyJsonString(const FString& JsonString)
    {
        return JsonString.Equals(FString("{}")) ||
            JsonString.Equals(FString("{\r\n}")) ||
            JsonString.Equals(FString("{\n}")) ||
            JsonString.Equals(FString("{ }"));
    }

    template<typename RequestType>
    static FString UStructToJsonString(RequestType RequestStruct)
    {
        FString ContentString = "";
#if ENGINE_MAJOR_VERSION < 5
        FJsonObjectConverter::UStructToJsonObjectString(RequestType::StaticStruct(), &RequestStruct, ContentString, 0, 0);
        if (IsEmptyJsonString(ContentString))
        {
            ContentString = FString();
        }
#else
        if (!std::is_same_v<RequestType, FLootLockerEmptyRequest>)
        {
            FJsonObjectConverter::UStructToJsonObjectString(RequestType::StaticStruct(), &RequestStruct, ContentString, 0, 0);
        }
#endif
        return ContentString;
    }

    template<typename RequestType>
    static TSharedRef<FJsonObject> UStructToJsonObject(RequestType RequestStruct)
    {
        TSharedRef<FJsonObject> JsonObject = MakeShareable(new FJsonObject());
#if ENGINE_MAJOR_VERSION < 5
        if (!FJsonObjectConverter::UStructToJsonObject(RequestType::StaticStruct(), &RequestStruct, JsonObject, 0, 0))
        {
            JsonObject = MakeShareable(new FJsonObject());
        }
#else
        if (!std::is_same_v<RequestType, FLootLockerEmptyRequest>)
        {
            if (!FJsonObjectConverter::UStructToJsonObject(RequestType::StaticStruct(), &RequestStruct, JsonObject, 0, 0))
            {
                JsonObject = MakeShareable(new FJsonObject());
            }
        }
#endif
        return JsonObject;
    }

	FString JsonObjectToString(const TSharedRef<FJsonObject>& JsonObject);

	FString JsonValueToString(const TSharedRef<FJsonValue>& JsonValue);
}

template<typename ResponseType>
struct LLAPI
{
    DECLARE_DELEGATE_OneParam(FResponseInspectorCallback, ResponseType&);

    template<typename CppDelegate>
    static FResponseCallback CreateLambda(const CppDelegate& OnCompletedRequest, const FResponseInspectorCallback& ResponseInspectorCallback)
    {
        FResponseCallback sessionResponse = FResponseCallback::CreateLambda([OnCompletedRequest, ResponseInspectorCallback](FLootLockerResponse response)
        {
            ResponseType ResponseStruct;
            
            if(!response.FullTextFromServer.IsEmpty())
            {
                FJsonObjectConverter::JsonObjectStringToUStruct<ResponseType>(response.FullTextFromServer, &ResponseStruct, 0, 0);
            }
            ResponseStruct.success = response.success;
            ResponseStruct.StatusCode = response.StatusCode;
            ResponseStruct.FullTextFromServer = response.FullTextFromServer;
            ResponseStruct.Context = response.Context;
            if (!ResponseStruct.success)
            {
                ResponseStruct.ErrorData = response.ErrorData;
            }
            ResponseInspectorCallback.ExecuteIfBound(ResponseStruct);
            OnCompletedRequest.ExecuteIfBound(ResponseStruct);
        });
        return sessionResponse;
    }

    template<typename RequestType, typename CppDelegate>
    static FString CallAPI(RequestType RequestStruct, FLootLockerEndPoints Endpoint, const TArray<FStringFormatArg>& InOrderedArguments, const TMultiMap<FString, FString> QueryParams, const FLootLockerPlayerData& PlayerData, const CppDelegate& OnCompletedRequest, const FResponseInspectorCallback& ResponseInspectorCallback = LLAPI<ResponseType>::FResponseInspectorCallback::CreateLambda([](const ResponseType& Ignored) {}), TMap<FString, FString> CustomHeaders = TMap<FString, FString>())
    {
        FString ContentString = LootLockerUtilities::UStructToJsonString(RequestStruct);
        return LLAPI<ResponseType>::CallAPIUsingRawJSON(ContentString, Endpoint, InOrderedArguments, QueryParams, PlayerData, OnCompletedRequest, ResponseInspectorCallback, CustomHeaders);
    }

    template<typename CppDelegate>
    static FString CallAPIUsingRawJSON(FString& ContentString, FLootLockerEndPoints Endpoint, const TArray<FStringFormatArg>& InOrderedArguments, const TMultiMap<FString, FString> QueryParams, const FLootLockerPlayerData& PlayerData, const CppDelegate& OnCompletedRequest, const FResponseInspectorCallback& ResponseInspectorCallback = LLAPI<ResponseType>::FResponseInspectorCallback::CreateLambda([](const ResponseType& Ignored) {}), TMap<FString, FString> CustomHeaders = TMap<FString, FString>())
    {
        // calculate endpoint
        const ULootLockerConfig* Config = GetDefault<ULootLockerConfig>();
        FString EndpointWithArguments = FString::Format(*Endpoint.endpoint, FStringFormatNamedArguments{ {"domainKey", Config && !Config->DomainKey.IsEmpty() ? Config->DomainKey + "." : ""} });
        TArray<FStringFormatArg> UrlEncodedPathParams;
        for (const FStringFormatArg& InOrderedArgument : InOrderedArguments)
        {
            switch (InOrderedArgument.Type)
            {
            case FStringFormatArg::Int:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString::FromInt(InOrderedArgument.IntValue)));
                break;
            case FStringFormatArg::UInt:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString::FromInt(InOrderedArgument.UIntValue)));
                break;
            case FStringFormatArg::Double:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString::SanitizeFloat(InOrderedArgument.DoubleValue)));
                break;
            case FStringFormatArg::String:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(InOrderedArgument.StringValue));
                break;
#if ENGINE_MAJOR_VERSION >= 5
            case FStringFormatArg::StringLiteralANSI:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralANSIValue)));
                break;
            case FStringFormatArg::StringLiteralWIDE:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralWIDEValue)));
                break;
            case FStringFormatArg::StringLiteralUCS2:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralUCS2Value)));
                break;
            case FStringFormatArg::StringLiteralUTF8:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralUTF8Value)));
                break;
#else
            case FStringFormatArg::StringLiteral:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralValue)));
                break;
#endif
            }
        }
        EndpointWithArguments = FString::Format(*EndpointWithArguments, UrlEncodedPathParams);

        if (QueryParams.Num() != 0)
        {
            FString Delimiter = "?";
            for (const TPair<FString, FString>& Pair : QueryParams)
            {
                EndpointWithArguments = EndpointWithArguments + Delimiter + FGenericPlatformHttp::UrlEncode(Pair.Key) + "=" + FGenericPlatformHttp::UrlEncode(Pair.Value);
                Delimiter = "&";
            }
        }
        const FString RequestMethod = LootLockerHttpMethodUtils::GetVerbString(Endpoint.requestMethod);

        // create callback lambda
        const FResponseCallback SessionResponse = CreateLambda<CppDelegate>(OnCompletedRequest, ResponseInspectorCallback);

        // send request
        return ULootLockerHttpClient::SendApi(EndpointWithArguments, RequestMethod, ContentString, SessionResponse, PlayerData, CustomHeaders);
    }

    template<typename CppDelegate>
    static FString UploadFileAPI(FString File, FLootLockerEndPoints Endpoint, const TArray<FStringFormatArg>& InOrderedArguments, const TMap<FString, FString> AdditionalData, const FLootLockerPlayerData& PlayerData, const CppDelegate& OnCompletedRequest, const FResponseInspectorCallback& ResponseInspectorCallback = LLAPI<ResponseType>::FResponseInspectorCallback::CreateLambda([](const ResponseType& Ignored) {}), TMap<FString, FString> CustomHeaders = TMap<FString, FString>())
    {
        
        // calculate endpoint
        const ULootLockerConfig* Config = GetDefault<ULootLockerConfig>();
        FString EndpointWithArguments = FString::Format(*Endpoint.endpoint, FStringFormatNamedArguments{ {"domainKey", Config && !Config->DomainKey.IsEmpty() ? Config->DomainKey + "." : ""} });
        TArray<FStringFormatArg> UrlEncodedPathParams;
        for (const FStringFormatArg& InOrderedArgument : InOrderedArguments)
        {
            switch (InOrderedArgument.Type)
            {
            case FStringFormatArg::Int:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString::FromInt(InOrderedArgument.IntValue)));
                break;
            case FStringFormatArg::UInt:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString::FromInt(InOrderedArgument.UIntValue)));
                break;
            case FStringFormatArg::Double:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString::SanitizeFloat(InOrderedArgument.DoubleValue)));
                break;
            case FStringFormatArg::String:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(InOrderedArgument.StringValue));
                break;
#if ENGINE_MAJOR_VERSION >= 5
            case FStringFormatArg::StringLiteralANSI:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralANSIValue)));
                break;
            case FStringFormatArg::StringLiteralWIDE:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralWIDEValue)));
                break;
            case FStringFormatArg::StringLiteralUCS2:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralUCS2Value)));
                break;
            case FStringFormatArg::StringLiteralUTF8:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralUTF8Value)));
                break;
#else
            case FStringFormatArg::StringLiteral:
                UrlEncodedPathParams.Add(FGenericPlatformHttp::UrlEncode(FString(InOrderedArgument.StringLiteralValue)));
                break;
#endif
            }
        }
        EndpointWithArguments = FString::Format(*EndpointWithArguments, UrlEncodedPathParams);
        
        const FString RequestMethod = LootLockerHttpMethodUtils::GetVerbString(Endpoint.requestMethod);

        // create callback lambda
        const FResponseCallback SessionResponse = CreateLambda<CppDelegate>(OnCompletedRequest, ResponseInspectorCallback);

        // send request
        return ULootLockerHttpClient::UploadFile(EndpointWithArguments, RequestMethod, File, AdditionalData, SessionResponse, PlayerData, CustomHeaders);
    }
};
