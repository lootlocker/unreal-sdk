// Copyright LootLocker AB

#include "GameAPI/LootLockerPublisherAccountRequestHandler.h"

#include "LootLockerGameEndpoints.h"
#include "LootLockerSDKManager.h"
#include "GameAPI/LootLockerMiscellaneousRequestHandler.h"
#include "Utils/LootLockerUtilities.h"

namespace
{
    // The publisher-account routes sit at the domain root rather than under /game, and several optional
    // fields must be omitted rather than sent as their zero value. The bodies are therefore serialized
    // through UStructToJsonObject and the optional fields removed afterwards.

    // The enumerator name is the wire value. GetNameStringByValue is used rather than
    // ULootLockerEnumUtils::GetEnum because that helper is backed by GetDisplayNameTextByValue, which reads
    // the UMETA display name ("Not Set") rather than the enumerator name ("not_set").
    FString ScopeKindToWire(const ELootLockerPublisherAccountScopeKind Kind)
    {
        const UEnum* Enum = StaticEnum<ELootLockerPublisherAccountScopeKind>();
        if (Enum == nullptr)
        {
            return FString();
        }

        FString Name = Enum->GetNameStringByValue(static_cast<int64>(Kind));

        // Strip the "ELootLockerPublisherAccountScopeKind::" prefix that GetNameStringByValue includes.
        int32 SeparatorIndex = INDEX_NONE;
        if (Name.FindLastChar(TEXT(':'), SeparatorIndex))
        {
            Name = Name.RightChop(SeparatorIndex + 1);
        }

        // An unset scope names no login, so it is omitted rather than sent as a name.
        return Name == TEXT("NotSet") ? FString() : Name.ToLower();
    }

    // The scope pair is additive: an unset scope sends neither field, which is the publisher login.
    void AddScope(const TSharedRef<FJsonObject>& JsonObject, const FLootLockerPublisherAccountScope& Scope)
    {
        const FString ScopeKind = ScopeKindToWire(Scope.Kind);
        if (!ScopeKind.IsEmpty())
        {
            JsonObject->SetStringField(TEXT("scope_kind"), ScopeKind);
        }

        if (Scope.Scope_id != 0)
        {
            JsonObject->SetNumberField(TEXT("scope_id"), static_cast<double>(Scope.Scope_id));
        }
    }

    FString SignUpRequestToJsonString(const FLootLockerPublisherAccountSignUpRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }
    FString LoginRequestToJsonString(const FLootLockerPublisherAccountLoginRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString RequestVerificationRequestToJsonString(const FLootLockerPublisherAccountRequestVerificationRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString RequestPasswordResetRequestToJsonString(const FLootLockerPublisherAccountRequestPasswordResetRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString RequestMagicLinkRequestToJsonString(const FLootLockerPublisherAccountRequestMagicLinkRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString ExchangeSessionRequestToJsonString(const FLootLockerPublisherAccountExchangeSessionRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);

        // Omitted rather than sent empty: the server refuses a version it cannot parse, and an empty string is
        // not the same as no version at all.
        if (Request.Game_version.IsEmpty())
        {
            JsonObject->RemoveField(TEXT("game_version"));
        }

        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString TokenOnlyRequestToJsonString(const FString& Token)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetStringField(TEXT("token"), Token);
        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString CompleteLeaseRequestToJsonString(const FLootLockerPublisherAccountCompleteLeaseRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);

        if (Request.Nonce.IsEmpty())
        {
            JsonObject->RemoveField(TEXT("nonce"));
        }

        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    // The legacy game id of the configured game, resolved once per API key.
    int64 CachedGameId = 0;
    FString CachedGameIdApiKey;
}

void ULootLockerPublisherAccountRequestHandler::ResolveGameId(const TFunction<void(int64 GameId, bool bSuccess)>& OnResolved)
{
    const ULootLockerConfig* Config = GetDefault<ULootLockerConfig>();
    const FString ApiKey = Config != nullptr ? Config->LootLockerGameKey : FString();

    if (ApiKey.IsEmpty())
    {
        OnResolved(0, false);
        return;
    }

    if (CachedGameId != 0 && CachedGameIdApiKey == ApiKey)
    {
        OnResolved(CachedGameId, true);
        return;
    }

    // Goes through LootLockerSDKManager so the initialization check is the SDK's own rather than a
    // second one here.
    ULootLockerSDKManager::GetGameInfo(FGameInfoResponseDelegate::CreateLambda(
        [ApiKey, OnResolved](const FLootLockerGameInfoResponse& Response)
        {
            if (!Response.success || Response.Info.Game_id == 0)
            {
                OnResolved(0, false);
                return;
            }

            CachedGameId = Response.Info.Game_id;
            CachedGameIdApiKey = ApiKey;
            OnResolved(CachedGameId, true);
        }));
}

void ULootLockerPublisherAccountRequestHandler::ClearGameIdCache()
{
    CachedGameId = 0;
    CachedGameIdApiKey.Empty();
}

bool ULootLockerPublisherAccountRequestHandler::IsDevelopmentMode()
{
    // The prod environment is effectively dead, so this is always the development game.
    return true;
}

FString ULootLockerPublisherAccountRequestHandler::ScopeKindToWireValue(const ELootLockerPublisherAccountScopeKind Kind)
{
    return ScopeKindToWire(Kind);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountSignUp(const FLootLockerPublisherAccountSignUpRequest& Request, const FLootLockerPublisherAccountSignUpResponseDelegate& OnCompletedRequest)
{
    FString ContentString = SignUpRequestToJsonString(Request);
    return LLAPI<FLootLockerPublisherAccountSignUpResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountSignUpEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountLogin(const FLootLockerPublisherAccountLoginRequest& Request, const FLootLockerPublisherAccountSessionResponseDelegate& OnCompletedRequest)
{
    FString ContentString = LoginRequestToJsonString(Request);
    return LLAPI<FLootLockerPublisherAccountSessionResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountLoginEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountRequestVerification(const FLootLockerPublisherAccountRequestVerificationRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FString ContentString = RequestVerificationRequestToJsonString(Request);
    return LLAPI<FLootLockerResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountRequestVerificationEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountConfirmVerification(const FString& Token, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
    JsonObject->SetStringField(TEXT("token"), Token);
    FString ContentString = LootLockerUtilities::JsonObjectToString(JsonObject);
    return LLAPI<FLootLockerResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountConfirmVerificationEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountRequestPasswordReset(const FLootLockerPublisherAccountRequestPasswordResetRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FString ContentString = RequestPasswordResetRequestToJsonString(Request);
    return LLAPI<FLootLockerResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountRequestPasswordResetEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountConfirmPasswordReset(const FString& Token, const FString& Password, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
    JsonObject->SetStringField(TEXT("token"), Token);
    JsonObject->SetStringField(TEXT("password"), Password);
    FString ContentString = LootLockerUtilities::JsonObjectToString(JsonObject);
    return LLAPI<FLootLockerResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountConfirmPasswordResetEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountRequestMagicLink(const FLootLockerPublisherAccountRequestMagicLinkRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FString ContentString = RequestMagicLinkRequestToJsonString(Request);
    return LLAPI<FLootLockerResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountRequestMagicLinkEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountConfirmMagicLink(const FString& Token, const FLootLockerPublisherAccountSessionResponseDelegate& OnCompletedRequest)
{
    FString ContentString = TokenOnlyRequestToJsonString(Token);
    return LLAPI<FLootLockerPublisherAccountSessionResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountConfirmMagicLinkEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountExchangeSession(const FString& PublisherToken, const FString& GameVersion, const FLootLockerPublisherAccountExchangeSessionResponseDelegate& OnCompletedRequest)
{
    ResolveGameId([PublisherToken, GameVersion, OnCompletedRequest](const int64 GameId, const bool bSuccess)
    {
        if (!bSuccess)
        {
            FLootLockerPublisherAccountExchangeSessionResponse Response;
            Response.success = false;
            Response.ErrorData.Message = TEXT("Could not resolve the game id for the configured API key.");
            OnCompletedRequest.ExecuteIfBound(Response);
            return;
        }

        FLootLockerPublisherAccountExchangeSessionRequest Request;
        Request.Game_id = GameId;
        Request.Token = PublisherToken;
        Request.Game_version = GameVersion;

        FString ContentString = ExchangeSessionRequestToJsonString(Request);
        LLAPI<FLootLockerPublisherAccountExchangeSessionResponse>::CallAPIUsingRawJSON(
            ContentString,
            ULootLockerGameEndpoints::PublisherAccountExchangeSessionEndpoint,
            {},
            EmptyQueryParams,
            FLootLockerPlayerData(),
            OnCompletedRequest);
    });

    return FString();
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountRevokeSession(const FString& PublisherToken, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FString ContentString = TokenOnlyRequestToJsonString(PublisherToken);
    return LLAPI<FLootLockerResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountRevokeSessionEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountListSessions(const FString& PublisherToken, const FLootLockerPublisherAccountListSessionsResponseDelegate& OnCompletedRequest)
{
    FString ContentString = TokenOnlyRequestToJsonString(PublisherToken);
    return LLAPI<FLootLockerPublisherAccountListSessionsResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountListSessionsEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountDeleteAccount(const FString& PublisherToken, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FString ContentString = TokenOnlyRequestToJsonString(PublisherToken);
    return LLAPI<FLootLockerResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountDeleteAccountEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountCompleteLease(const FString& LeaseCode, const FString& PublisherToken, const FString& Nonce, const FLootLockerPublisherAccountCompleteLeaseResponseDelegate& OnCompletedRequest)
{
    FLootLockerPublisherAccountCompleteLeaseRequest Request;
    Request.Lease_code = LeaseCode;
    Request.Token = PublisherToken;
    Request.Nonce = Nonce;

    FString ContentString = CompleteLeaseRequestToJsonString(Request);
    return LLAPI<FLootLockerPublisherAccountCompleteLeaseResponse>::CallAPIUsingRawJSON(
        ContentString,
        ULootLockerGameEndpoints::PublisherAccountCompleteLeaseEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}
