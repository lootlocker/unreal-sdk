// Copyright LootLocker AB

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "LootLockerResponse.h"
#include "LootLockerPlayerData.h"
#include "LootLockerPublisherAccountRequestHandler.generated.h"

//==================================================
// Data Definitions
//==================================================

/**
 * The login a publisher-account request is made through, and the login a remote-session lease names.
 *
 * A publisher account spans every game of a publisher. The player signs up or signs in once, receives a
 * publisher session, and exchanges it for a normal game session in whichever of the publisher's games they
 * are playing. A publisher can also run named franchise logins beneath its own, each covering a subset of
 * its games.
 *
 * NotSet names no login. That is the behaviour every game had before publisher accounts existed: a lease
 * that names no login may be completed by any login and its redirect stays on /connect.
 *
 * The member names are the wire values, so the enum serializes as-is and an unset value is omitted by the
 * ShouldSerialize helpers rather than sent as a name.
 */
UENUM(BlueprintType)
enum class ELootLockerPublisherAccountScopeKind : uint8
{
    /** Name no login. Any login may complete a lease that names none. */
    not_set = 0 UMETA(DisplayName = "Not Set"),
    /** The publisher's own login. Takes no scope id. */
    publisher = 1 UMETA(DisplayName = "Publisher"),
    /** One franchise login of the publisher. Requires a scope id. */
    franchise = 2 UMETA(DisplayName = "Franchise"),
};

/**
 * The optional pair that names the login a publisher-account request is made through.
 *
 * Leave Kind as not_set for the publisher login.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountScope
{
    GENERATED_BODY()

    /** Which login the request is for. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The account scope id of a franchise login. Required with franchise, rejected otherwise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;
};

//==================================================
// Request Definitions
//==================================================

/**
 * Registers a publisher account for the publisher that owns the configured game.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountSignUpRequest
{
    GENERATED_BODY()

    /** The game API key, taken from the configured game. The publisher is resolved from it. */
    UPROPERTY(BlueprintReadOnly, Category = "LootLocker")
    FString Game_api_key = "";

    /** The prod environment is effectively dead, so this is always the development game. */
    UPROPERTY(BlueprintReadOnly, Category = "LootLocker")
    bool Development_mode = true;

    /** The account email address. Trimmed and lowercased by the server. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Email = "";

    /** The account password. 8 to 72 bytes. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Password = "";

    /** The login to sign up through. Leave unset for the publisher login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Scope_kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The account scope id of a franchise login. Required with franchise, rejected otherwise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;
};

/**
 * Signs in to a publisher account and issues a publisher session.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountLoginRequest
{
    GENERATED_BODY()

    /** The legacy id of any game owned by the publisher. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Game_id = 0;

    /** The account email address. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Email = "";

    /** The account password. 8 to 72 bytes. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Password = "";

    /** The login to sign in through. Leave unset for the publisher login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Scope_kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The account scope id of a franchise login. Required with franchise, rejected otherwise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;
};

/**
 * Mails a verification link to a publisher account.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountRequestVerificationRequest
{
    GENERATED_BODY()

    /** The legacy id of any game owned by the publisher. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Game_id = 0;

    /** The account email address. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Email = "";

    /** The login the account belongs to. Leave unset for the publisher login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Scope_kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The account scope id of a franchise login. Required with franchise, rejected otherwise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;
};

/**
 * Spends the token from a verification link.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountConfirmVerificationRequest
{
    GENERATED_BODY()

    /** The single-use token from the emailed link. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";
};

/**
 * Mails a password reset link to a publisher account.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountRequestPasswordResetRequest
{
    GENERATED_BODY()

    /** The legacy id of any game owned by the publisher. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Game_id = 0;

    /** The account email address. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Email = "";

    /** The login the account belongs to. Leave unset for the publisher login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Scope_kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The account scope id of a franchise login. Required with franchise, rejected otherwise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;
};

/**
 * Spends the token from a password reset link and replaces the password.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountConfirmPasswordResetRequest
{
    GENERATED_BODY()

    /** The single-use token from the emailed link. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";

    /** The new password. 8 to 72 bytes. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Password = "";
};

/**
 * Mails a sign-in link, creating the account when the mailbox has none.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountRequestMagicLinkRequest
{
    GENERATED_BODY()

    /** The game API key, taken from the configured game. The publisher is resolved from it. */
    UPROPERTY(BlueprintReadOnly, Category = "LootLocker")
    FString Game_api_key = "";

    /** The prod environment is effectively dead, so this is always the development game. */
    UPROPERTY(BlueprintReadOnly, Category = "LootLocker")
    bool Development_mode = true;

    /** The account email address. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Email = "";

    /** The login to sign in through. Leave unset for the publisher login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Scope_kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The account scope id of a franchise login. Required with franchise, rejected otherwise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;
};

/**
 * Spends the token from a magic link and answers a publisher session.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountConfirmMagicLinkRequest
{
    GENERATED_BODY()

    /** The single-use token from the emailed link. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";
};

/**
 * Exchanges a publisher session for a game session.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountExchangeSessionRequest
{
    GENERATED_BODY()

    /** The legacy id of the game to open a player session in. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Game_id = 0;

    /** The publisher session token from login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";

    /** Optional game version recorded on the player session. Must be numeric dot-separated. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Game_version = "";
};

/**
 * Revokes a publisher session and every game session it minted.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountRevokeSessionRequest
{
    GENERATED_BODY()

    /** The publisher session token from login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";
};

/**
 * Lists the caller's live publisher sessions.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountListSessionsRequest
{
    GENERATED_BODY()

    /** The publisher session token from login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";
};

/**
 * Deletes the account that owns the publisher session.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountDeleteAccountRequest
{
    GENERATED_BODY()

    /** The publisher session token from login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";
};

/**
 * Completes a remote-login lease with a signed-in publisher session.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountCompleteLeaseRequest
{
    GENERATED_BODY()

    /** The lease code the redirect URL carried. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Lease_code = "";

    /** The publisher session token from login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";

    /** Optional cross-check. When present it must be the lease's nonce. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Nonce = "";
};

//==================================================
// Response Definitions
//==================================================

/**
 * The answer to a successful signup. The body does not vary, so it says nothing about whether the address
 * was already registered.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountSignUpResponse : public FLootLockerResponse
{
    GENERATED_BODY()
};

/**
 * A publisher session: the token, the publisher it acts for, and the login it was minted through.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountSessionResponse : public FLootLockerResponse
{
    GENERATED_BODY()

    /**
     * The opaque publisher session token. Send it on exchange, revoke, list, delete and lease. Never log it.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";

    /** The organisation id the session acts for. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Publisher_id = 0;

    /** The login the session acts for: publisher or franchise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Scope_kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The organisation id for a publisher session, the account scope id for a franchise session. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;
};

/**
 * The game session a publisher session was exchanged for.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountExchangeSessionResponse : public FLootLockerResponse
{
    GENERATED_BODY()

    /** The game session token. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Token = "";

    /** The game the session belongs to. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Game_id = 0;

    /** The legacy player id. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Player_id = 0;

    /** The player's ULID. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Player_ulid = "";

    /** The identity ULID that joins this player to the publisher account. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Identity_id = "";

    /** True when the player was created by this exchange. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Is_new = false;
};

/**
 * One game session a publisher session minted.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountGameSession
{
    GENERATED_BODY()

    /** The game the session belongs to. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Game_id = 0;

    /** The legacy player id. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Player_id = 0;

    /** The game session's start time, as the session store wrote it. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Started_at = FDateTime(0);

    /** The last time the game session was touched. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Last_seen = FDateTime(0);
};

/**
 * One live publisher session of the caller.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountSession
{
    GENERATED_BODY()

    /** The publisher the session belongs to. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Publisher_id = 0;

    /** The scope kind stamped on the session at login. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPublisherAccountScopeKind Scope_kind = ELootLockerPublisherAccountScopeKind::not_set;

    /** The publisher id for a publisher scope, the franchise scope id otherwise. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Scope_id = 0;

    /** The live game sessions this publisher session minted. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerPublisherAccountGameSession> Game_sessions;
};

/**
 * The caller's live publisher sessions.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountListSessionsResponse : public FLootLockerResponse
{
    GENERATED_BODY()

    /** One entry per live publisher session of the caller's identity. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerPublisherAccountSession> Sessions;
};

/**
 * The answer to completing a remote-login lease.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerPublisherAccountCompleteLeaseResponse : public FLootLockerResponse
{
    GENERATED_BODY()

    /** The game the lease belongs to: the game to return to. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int64 Game_id = 0;

    /** True when completing the lease created this player. */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Is_new = false;
};

//==================================================
// C++ Delegate Definitions
//==================================================

/** C++ response callback delegate; receives an @ref FLootLockerPublisherAccountSignUpResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerPublisherAccountSignUpResponseDelegate, FLootLockerPublisherAccountSignUpResponse);
/** C++ response callback delegate; receives an @ref FLootLockerPublisherAccountSessionResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerPublisherAccountSessionResponseDelegate, FLootLockerPublisherAccountSessionResponse);
/** C++ response callback delegate; receives an @ref FLootLockerPublisherAccountExchangeSessionResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerPublisherAccountExchangeSessionResponseDelegate, FLootLockerPublisherAccountExchangeSessionResponse);
/** C++ response callback delegate; receives an @ref FLootLockerPublisherAccountListSessionsResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerPublisherAccountListSessionsResponseDelegate, FLootLockerPublisherAccountListSessionsResponse);
/** C++ response callback delegate; receives an @ref FLootLockerPublisherAccountCompleteLeaseResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerPublisherAccountCompleteLeaseResponseDelegate, FLootLockerPublisherAccountCompleteLeaseResponse);

//==================================================
// Interface Definition
//==================================================

/**
 * The publisher-account surface: one account per player per publisher, exchanged per game for a player
 * session.
 *
 * The routes sit at the domain root rather than under /game, and several optional fields must be omitted
 * rather than sent as their zero value, so the bodies are serialized by hand.
 */
UCLASS()
class LOOTLOCKERSDK_API ULootLockerPublisherAccountRequestHandler : public UObject
{
    GENERATED_BODY()

public:
    /**
     * Resolve the legacy game id of the configured game, or answer an empty string when it cannot be
     * resolved.
     *
     * The publisher-account doors that read an account name their game by legacy id, and the SDK has never
     * exposed that concept. It is resolved from the configured API key through GetGameInfo and cached, so no
     * publisher-account method has to ask the caller for it.
     */
    static void ResolveGameId(const TFunction<void(int64 GameId, bool bSuccess)>& OnResolved);

    /** Clear the cached game id. Called when the configured API key changes. */
    static void ClearGameIdCache();

    /** Whether the configured API key names the development game. */
    static bool IsDevelopmentMode();

    static FString PublisherAccountSignUp(const FLootLockerPublisherAccountSignUpRequest& Request, const FLootLockerPublisherAccountSignUpResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountLogin(const FLootLockerPublisherAccountLoginRequest& Request, const FLootLockerPublisherAccountSessionResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountRequestVerification(const FLootLockerPublisherAccountRequestVerificationRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest);
    static FString PublisherAccountConfirmVerification(const FString& Token, const FLootLockerDefaultDelegate& OnCompletedRequest);
    static FString PublisherAccountRequestPasswordReset(const FLootLockerPublisherAccountRequestPasswordResetRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest);
    static FString PublisherAccountConfirmPasswordReset(const FString& Token, const FString& Password, const FLootLockerDefaultDelegate& OnCompletedRequest);
    static FString PublisherAccountRequestMagicLink(const FLootLockerPublisherAccountRequestMagicLinkRequest& Request, const FLootLockerDefaultDelegate& OnCompletedRequest);
    static FString PublisherAccountConfirmMagicLink(const FString& Token, const FLootLockerPublisherAccountSessionResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountExchangeSession(const FString& PublisherToken, const FString& GameVersion, const FLootLockerPublisherAccountExchangeSessionResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountRevokeSession(const FString& PublisherToken, const FLootLockerDefaultDelegate& OnCompletedRequest);
    static FString PublisherAccountListSessions(const FString& PublisherToken, const FLootLockerPublisherAccountListSessionsResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountDeleteAccount(const FString& PublisherToken, const FLootLockerDefaultDelegate& OnCompletedRequest);
    static FString PublisherAccountCompleteLease(const FString& LeaseCode, const FString& PublisherToken, const FString& Nonce, const FLootLockerPublisherAccountCompleteLeaseResponseDelegate& OnCompletedRequest);
};
