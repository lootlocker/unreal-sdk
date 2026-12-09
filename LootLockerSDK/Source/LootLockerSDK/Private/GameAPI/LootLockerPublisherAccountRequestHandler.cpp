// Copyright LootLocker AB

#include "GameAPI/LootLockerPublisherAccountRequestHandler.h"

#include "LootLockerGameEndpoints.h"
#include "LootLockerSDKManager.h"
#include "GameAPI/LootLockerMiscellaneousRequestHandler.h"
#include "Utils/LootLockerUtilities.h"

namespace
{
    // The publisher-account routes sit at the domain root rather than under /game, and the optional fields
    // must be omitted rather than sent as their zero value: the server reads an absent scope_kind as the
    // publisher login but refuses "not_set", and refuses a game_version it cannot parse. The bodies are
    // therefore serialized by the SDK's own converter and the unset fields removed afterwards.

    // The scope pair is additive: an unset scope sends neither field, which is the publisher login.
    // The id is only meaningful for a franchise login, and the backend refuses a scope on any other
    // login, so it is dropped unless the kind is franchise. Gating on the kind as well as the value
    // means a stale id left over from a previous franchise choice can never be sent alongside a
    // publisher login.
    template<typename RequestType>
    FString ScopedRequestToJsonString(const RequestType& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);

        if (Request.Scope_kind == ELootLockerPublisherAccountScopeKind::not_set)
        {
            JsonObject->RemoveField(TEXT("scope_kind"));
        }

        if (Request.Scope_id == 0 || Request.Scope_kind != ELootLockerPublisherAccountScopeKind::franchise)
        {
            JsonObject->RemoveField(TEXT("scope_id"));
        }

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

    FString CompleteLeaseRequestToJsonString(const FLootLockerPublisherAccountCompleteLeaseRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(Request);

        if (Request.Nonce.IsEmpty())
        {
            JsonObject->RemoveField(TEXT("nonce"));
        }

        return LootLockerUtilities::FStringFromJsonObject(JsonObject);
    }

    // The legacy game id of the configured game. The API key is a constant in the config, so the id is
    // resolved once and reused rather than re-read on every call.
    int64 CachedGameId = 0;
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

    if (CachedGameId != 0)
    {
        OnResolved(CachedGameId, true);
        return;
    }

    // Goes through LootLockerSDKManager so the initialization check is the SDK's own rather than a
    // second one here.
    ULootLockerSDKManager::GetGameInfo(FGameInfoResponseDelegate::CreateLambda(
        [OnResolved](const FLootLockerGameInfoResponse& Response)
        {
            if (!Response.success || Response.Info.Game_id == 0)
            {
                OnResolved(0, false);
                return;
            }

            CachedGameId = Response.Info.Game_id;
            OnResolved(CachedGameId, true);
        }));
}

bool ULootLockerPublisherAccountRequestHandler::IsDevelopmentMode()
{
    // The prod environment is effectively dead, so this is always the development game.
    return true;
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountSignUp(const FLootLockerPublisherAccountSignUpRequest& Request, const FLootLockerPublisherAccountSignUpResponseDelegate& OnCompletedRequest)
{
    FString ContentString = ScopedRequestToJsonString(Request);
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
    FString ContentString = ScopedRequestToJsonString(Request);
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
    FString ContentString = ScopedRequestToJsonString(Request);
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
    FLootLockerPublisherAccountConfirmVerificationRequest Request;
    Request.Token = Token;
    return LLAPI<FLootLockerResponse>::CallAPI(
        Request,
        ULootLockerGameEndpoints::PublisherAccountConfirmVerificationEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountRequestPasswordReset(const FLootLockerPublisherAccountRequestPasswordResetRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FString ContentString = ScopedRequestToJsonString(Request);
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
    FLootLockerPublisherAccountConfirmPasswordResetRequest Request;
    Request.Token = Token;
    Request.Password = Password;
    return LLAPI<FLootLockerResponse>::CallAPI(
        Request,
        ULootLockerGameEndpoints::PublisherAccountConfirmPasswordResetEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountRequestMagicLink(const FLootLockerPublisherAccountRequestMagicLinkRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FString ContentString = ScopedRequestToJsonString(Request);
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
    FLootLockerPublisherAccountRevokeSessionRequest Request;
    Request.Token = Token;
    return LLAPI<FLootLockerPublisherAccountSessionResponse>::CallAPI(
        Request,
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

        LLAPI<FLootLockerPublisherAccountExchangeSessionResponse>::CallAPI(
            Request,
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
    FLootLockerPublisherAccountRevokeSessionRequest Request;
    Request.Token = PublisherToken;
    return LLAPI<FLootLockerResponse>::CallAPI(
        Request,
        ULootLockerGameEndpoints::PublisherAccountRevokeSessionEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountListSessions(const FString& PublisherToken, const FLootLockerPublisherAccountListSessionsResponseDelegate& OnCompletedRequest)
{
    FLootLockerPublisherAccountRevokeSessionRequest Request;
    Request.Token = PublisherToken;
    return LLAPI<FLootLockerPublisherAccountListSessionsResponse>::CallAPI(
        Request,
        ULootLockerGameEndpoints::PublisherAccountListSessionsEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}

FString ULootLockerPublisherAccountRequestHandler::PublisherAccountDeleteAccount(const FString& PublisherToken, const FLootLockerDefaultDelegate& OnCompletedRequest)
{
    FLootLockerPublisherAccountRevokeSessionRequest Request;
    Request.Token = PublisherToken;
    return LLAPI<FLootLockerResponse>::CallAPI(
        Request,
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

    return LLAPI<FLootLockerPublisherAccountCompleteLeaseResponse>::CallAPI(
        Request,
        ULootLockerGameEndpoints::PublisherAccountCompleteLeaseEndpoint,
        {},
        EmptyQueryParams,
        FLootLockerPlayerData(),
        OnCompletedRequest);
}
