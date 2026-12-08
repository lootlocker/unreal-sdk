// Copyright LootLocker AB

#pragma once

#include "CoreMinimal.h"

#include "LootLockerPublisherAccountScope.generated.h"

/// @addtogroup Init
/// @{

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
 *
 * This lives in its own header rather than in the request handler because the file config also carries it:
 * a config struct must not have to include a request handler to describe a setting.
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

/// @}
