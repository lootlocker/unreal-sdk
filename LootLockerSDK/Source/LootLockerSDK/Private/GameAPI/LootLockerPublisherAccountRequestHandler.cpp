// Copyright LootLocker AB

#include "GameAPI/LootLockerPublisherAccountRequestHandler.h"

#include "LootLockerGameEndpoints.h"
#include "GameAPI/LootLockerMiscellaneousRequestHandler.h"
#include "Utils/LootLockerUtilities.h"

namespace
{
    // The publisher-account routes sit at the domain root rather than under /game, and several optional
    // fields must be omitted rather than sent as their zero value. The bodies are therefore serialized by
    // hand.

    FString ScopeKindToWire(const ELootLockerPublisherAccountScopeKind Kind)
    {
        switch (Kind)
        {
        case ELootLockerPublisherAccountScopeKind::Publisher:
            return TEXT("publisher");
        case ELootLockerPublisherAccountScopeKind::Franchise:
            return TEXT("franchise");
        default:
            return FString();
        }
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
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetStringField(TEXT("game_api_key"), Request.Game_api_key);
        JsonObject->SetBoolField(TEXT("development_mode"), Request.Development_mode);
        JsonObject->SetStringField(TEXT("email"), Request.Email);
        JsonObject->SetStringField(TEXT("password"), Request.Password);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::JsonObjectToString(JsonObject);
    }

    FString LoginRequestToJsonString(const FLootLockerPublisherAccountLoginRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetNumberField(TEXT("game_id"), static_cast<double>(Request.Game_id));
        JsonObject->SetStringField(TEXT("email"), Request.Email);
        JsonObject->SetStringField(TEXT("password"), Request.Password);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::JsonObjectToString(JsonObject);
    }

    FString RequestVerificationRequestToJsonString(const FLootLockerPublisherAccountRequestVerificationRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetNumberField(TEXT("game_id"), static_cast<double>(Request.Game_id));
        JsonObject->SetStringField(TEXT("email"), Request.Email);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::JsonObjectToString(JsonObject);
    }

    FString RequestPasswordResetRequestToJsonString(const FLootLockerPublisherAccountRequestPasswordResetRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetNumberField(TEXT("game_id"), static_cast<double>(Request.Game_id));
        JsonObject->SetStringField(TEXT("email"), Request.Email);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::JsonObjectToString(JsonObject);
    }

    FString RequestMagicLinkRequestToJsonString(const FLootLockerPublisherAccountRequestMagicLinkRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetStringField(TEXT("game_api_key"), Request.Game_api_key);
        JsonObject->SetBoolField(TEXT("development_mode"), Request.Development_mode);
        JsonObject->SetStringField(TEXT("email"), Request.Email);
        AddScope(JsonObject, Request.Scope);
        return LootLockerUtilities::JsonObjectToString(JsonObject);
    }

    FString ExchangeSessionRequestToJsonString(const FLootLockerPublisherAccountExchangeSessionRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetNumberField(TEXT("game_id"), static_cast<double>(Request.Game_id));
        JsonObject->SetStringField(TEXT("token"), Request.Token);

        // Omitted rather than sent empty: the server refuses a version it cannot parse, and an empty string is
        // not the same as no version at all.
        if (!Request.Game_version.IsEmpty())
        {
            JsonObject->SetStringField(TEXT("game_version"), Request.Game_version);
        }

        return LootLockerUtilities::JsonObjectToString(JsonObject);
    }

    FString TokenOnlyRequestToJsonString(const FString& Token)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetStringField(TEXT("token"), Token);
        return LootLockerUtilities::JsonObjectToString(JsonObject);
    }

    FString CompleteLeaseRequestToJsonString(const FLootLockerPublisherAccountCompleteLeaseRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetStringField(TEXT("lease_code"), Request.Lease_code);
        JsonObject->SetStringField(TEXT("token"), Request.Token);

        if (!Request.Nonce.IsEmpty())
        {
            JsonObject->SetStringField(TEXT("nonce"), Request.Nonce);
        }

        return LootLockerUtilities::JsonObjectToString(JsonObject);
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

    ULootLockerMiscellaneousRequestHandler::GetGameInfo(FGameInfoResponseDelegate::CreateLambda(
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
    const ULootLockerConfig* Config = GetDefault<ULootLockerConfig>();
    return Config != nullptr && Config->LootLockerGameKey.StartsWith(TEXT("dev_"));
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
