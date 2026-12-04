// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "LootLockerResponse.h"
#include "LootLockerPlayerData.h"
#include "LootLockerPlatformManager.h"
#include "LootLockerLeaderboardRequestHandler.generated.h"

/// @addtogroup Leaderboard
/// @{
UENUM(BlueprintType, Category = "LootLocker")
/** The kind of entity a player metadata reward applies to. */
enum class ELootLockerEntityType : uint8
{
    Unknown = 0,
    Player = 1,
    Character = 2,
    Item = 3,
};

UENUM(BlueprintType, Category = "LootLocker")
/** Entity kinds that can be given as leaderboard rewards. */
enum class ELootLockerLeaderboardRewardEntityKind : uint8
{
    Asset = 0,
    Currency = 1,
    Progression_Points = 2,
    Progression_Reset = 3,
    Group = 4,
    Platform_Key = 5,
    Player_Metadata = 6,
    File = 7,
    Discord_Role = 8,
    Item_Template = 9,
};
/// @}

USTRUCT(BlueprintType)
struct FLootLockerPlayer
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int id = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString public_uid = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString name = "";
};

USTRUCT(BlueprintType)
struct FLootLockerGetMemberRankResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString member_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int rank = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int score = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerPlayer player;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString metadata = "";
};

USTRUCT(BlueprintType)
struct FLootLockerMember
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString member_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int rank = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int score = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerPlayer player;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString metadata = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboard
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int leaderboard_id = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString leaderboard_key = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerGetMemberRankResponse rank;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString ulid = "";
};

USTRUCT(BlueprintType)
struct FLootLockerPagination
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int total = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int next_cursor = 0;
};

USTRUCT(BlueprintType)
struct FLootLockerGetByListOfMembersResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerMember> members;
};

USTRUCT(BlueprintType)
struct FLootLockerGetScoreListResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerPagination pagination;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerMember> items;
};

USTRUCT(BlueprintType)
struct FLootLockerGetAllMemberRanksResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerPagination pagination;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboard> leaderboards;
};

USTRUCT(BlueprintType)
struct FLootLockerSubmitScoreResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString member_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int rank = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int score = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString metadata = "";
};

USTRUCT(BlueprintType)
struct FLootLockerAssetRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString thumbnail = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString variation_name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString rental_option_name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString variation_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString rental_option_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int legacy_id = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString id = "";

};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardAssetReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerAssetRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString asset_variation_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString asset_rental_option_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int asset_id = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString asset_ulid = "";
};

USTRUCT(BlueprintType)
struct FLootLockerCurrencyRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString code = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString amount = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardCurrencyReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString amount = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerCurrencyRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString currency_id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerProgressionResetRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString key = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardProgressionResetReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString progression_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerProgressionResetRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";

};

USTRUCT(BlueprintType)
struct FLootLockerProgressionPointRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString key = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int amount = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString id = "";
};


USTRUCT(BlueprintType)
struct FLootLockerLeaderboardProgressionPointsReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerProgressionPointRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int amount = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString progression_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";

};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardRewardArgs
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int max = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int min = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString method = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString direction = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardDetailPredicates
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString type = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardRewardArgs args;
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardSchedule 
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString cron_expression = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString next_run = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString last_run = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FString> schedule;
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardPlatformKeyRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString campaign_name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerPlatform platform = ELootLockerPlatform::None;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardPlatformKeyReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardPlatformKeyRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString campaign_id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardPlayerMetadataRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerEntityType entity_type = ELootLockerEntityType::Unknown;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString key_name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString value_json = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardPlayerMetadataReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardPlayerMetadataRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerEntityType entity_type = ELootLockerEntityType::Unknown;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString key_name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString value_json = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardFileReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString file_key = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString file_name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool private_ = false;
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardDiscordRoleRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString guild_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString role_id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardDiscordRoleReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString updated_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardDiscordRoleRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString guild_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString role_id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardItemTemplateRewardDetails
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString item_type = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool consumable = false;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardItemTemplateReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardItemTemplateRewardDetails details;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString item_template_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int count = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardGroupRewardAssociation 
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerLeaderboardRewardEntityKind kind = ELootLockerLeaderboardRewardEntityKind::Asset;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardCurrencyReward currency;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardProgressionResetReward progression_reset;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardProgressionPointsReward progression_points;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardAssetReward asset;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardPlatformKeyReward platform_key;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardPlayerMetadataReward player_metadata;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardFileReward file;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardDiscordRoleReward discord_role;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardItemTemplateReward item_template;
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardGroupRewardMetadata
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString key = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString value = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardGroupReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString created_at = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString name = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString description = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardGroupRewardMetadata> metadata;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardGroupRewardAssociation> associations;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardReward
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerLeaderboardRewardEntityKind reward_kind = ELootLockerLeaderboardRewardEntityKind::Asset;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardDetailPredicates> predicates;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardCurrencyReward currency;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardProgressionResetReward progression_reset;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardProgressionPointsReward progression_points;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardAssetReward asset;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardGroupReward group;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString reward_id = "";

};

USTRUCT(BlueprintType)
/**
 * A pending manual reset for a leaderboard that has been requested but not yet processed.
 **/
struct FLootLockerLeaderboardUpcomingReset
{
    GENERATED_BODY()
    /**
     * The unique ID of this manual reset request.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Id = 0;
    /**
     * An optional human-readable name for this reset request.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
     * The UTC time at which this reset is scheduled to be processed (ISO 8601).
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Scheduled_for = "";
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardDetails
{
    GENERATED_BODY()
    /**
     * The date the Leaderboard was created.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Created_at = "";
    /**
     * The date the Leaderboard was last updated.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Updated_at = "";
    /**
     * The Leaderboard's Key.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Key = "";
    /**
     * The direction of the Leaderboard (Ascending / Descending).
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Direction_method = "";
    /**
     * The name of the Leaderboard.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
     * The type of the Leaderboard (Player / Generic).
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Type = "";
    /**
     * The Id of this leaderboard
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Id = 0;
    /**
     * The ulid of this leaderboard
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString ulid = "";
    /**
     * Will the score be overwritten even if it was less than the original score.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Overwrite_score_on_submit = false;
    /**
     * Does the Leaderboard have metadata.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Has_metadata = false;
    /**
     * Schedule of the Leaderboard.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardSchedule Schedule;
    /**
     * A List of rewards tied to the Leaderboard.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardReward> Rewards;
    /**
     * Pending manual resets that have been requested but not yet processed, ordered by scheduled_for ascending.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardUpcomingReset> Upcoming_resets;
};

USTRUCT(BlueprintType)
struct FLootLockerLeaderboardDetailsResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    /**
     * The date the Leaderboard was created.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Created_at = "";
    /**
     * The date the Leaderboard was last updated.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Updated_at = "";
    /**
     * The Leaderboard's Key.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Key = "";
    /**
     * The direction of the Leaderboard (Ascending / Descending).
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Direction_method = "";
    /**
     * The name of the Leaderboard.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
     * The type of the Leaderboard (Player / Generic).
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Type = "";
    /**
     * The id of this leaderboard
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Id = 0;
    /**
     * Will the score be overwritten even if it was less than the original score.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Overwrite_score_on_submit = false;
    /**
     * Does the Leaderboard have metadata.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Has_metadata = false;
    /**
     * Schedule of the Leaderboard.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerLeaderboardSchedule Schedule;
    /**
     * A List of rewards tied to the Leaderboard.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardReward> Rewards;
    /**
     * Pending manual resets that have been requested but not yet processed, ordered by scheduled_for ascending.
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardUpcomingReset> Upcoming_resets;
};

USTRUCT(BlueprintType)
struct FLootLockerSubmitScoreRequest
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString member_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int score = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString metadata = "";
};

USTRUCT(BlueprintType)
struct FLootLockerQueryScoreRequest
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int score = 0;
};

USTRUCT(BlueprintType)
struct FLootLockerIncrementScoreRequest
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString member_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int amount = 0;
};

USTRUCT(BlueprintType)
struct FLootLockerGetMemberRankRequest
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString leaderboard_key = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString member_id = "";
};

USTRUCT(BlueprintType)
struct FLootLockerGetScoreListRequest
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString leaderboard_key = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int count = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int after = 0;
};

USTRUCT(BlueprintType)
struct FLootLockerGetAllMemberRanksRequest
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString member_id = "";
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int count = 0;
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int after = 0;
};

USTRUCT(BlueprintType)
struct FLootLockerGetByListMembersRequest
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FString> members;
};

USTRUCT()
struct FLootLockerListLeaderboardsResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    /**
     * Pagination data for this request
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerIndexBasedPagination Pagination;
    /**
     * A list of players and details from the archived Leaderboard
     **/
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerLeaderboardDetails> Items;

};

/// @addtogroup Leaderboard
/// @{
/** C++ response callback delegate; receives an @ref FLootLockerListLeaderboardsResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerListLeaderboardsResponseDelegate, FLootLockerListLeaderboardsResponse);
/** C++ response callback delegate; receives an @ref FLootLockerGetMemberRankResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerGetMemberRankResponseDelegate, FLootLockerGetMemberRankResponse);
/** C++ response callback delegate; receives an @ref FLootLockerGetByListOfMembersResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerGetByListOfMembersResponseDelegate, FLootLockerGetByListOfMembersResponse);
/** C++ response callback delegate; receives an @ref FLootLockerGetScoreListResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerGetScoreListResponseDelegate, FLootLockerGetScoreListResponse);
/** C++ response callback delegate; receives an @ref FLootLockerSubmitScoreResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerSubmitScoreResponseDelegate, FLootLockerSubmitScoreResponse);
/** C++ response callback delegate; receives an @ref FLootLockerGetAllMemberRanksResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerGetAllMemberRanksResponseDelegate, FLootLockerGetAllMemberRanksResponse);
/** C++ response callback delegate; receives an @ref FLootLockerLeaderboardDetailsResponse result. */
DECLARE_DELEGATE_OneParam(FLootLockerLeaderboardDetailsResponseDelegate, FLootLockerLeaderboardDetailsResponse);

/// @}
UCLASS()
class LOOTLOCKERSDK_API ULootLockerLeaderboardRequestHandler : public UObject
{
    GENERATED_BODY()
public:
    ULootLockerLeaderboardRequestHandler() {};

    static FString ListLeaderboards(const FLootLockerPlayerData& PlayerData, int Count, int After, const FLootLockerListLeaderboardsResponseDelegate& OnCompletedRequest);
    static FString GetMemberRank(const FLootLockerPlayerData& PlayerData, const FLootLockerGetMemberRankRequest& MemberRequest, const FLootLockerGetMemberRankResponseDelegate& OnCompletedRequest);
    static FString GetByListOfMembers(const FLootLockerPlayerData& PlayerData, const FLootLockerGetByListMembersRequest& GetScoreByListRequests, FString LeaderboardKey, const FLootLockerGetByListOfMembersResponseDelegate& OnCompletedRequest);
    static FString GetScoreList(const FLootLockerPlayerData& PlayerData, const FLootLockerGetScoreListRequest& GetScoreListRequests, const FLootLockerGetScoreListResponseDelegate& OnCompletedRequest);
    static FString SubmitScore(const FLootLockerPlayerData& PlayerData, const FLootLockerSubmitScoreRequest& SubmitScoreRequests, FString LeaderboardKey, const FLootLockerSubmitScoreResponseDelegate& OnCompletedRequest);
    static FString QueryScore(const FLootLockerPlayerData& PlayerData, const FLootLockerQueryScoreRequest& QueryScoreRequests, FString LeaderboardKey, const FLootLockerSubmitScoreResponseDelegate& OnCompletedRequest);
    static FString IncrementScore(const FLootLockerPlayerData& PlayerData, const FLootLockerIncrementScoreRequest& IncrementScoreRequests, FString LeaderboardKey, const FLootLockerSubmitScoreResponseDelegate& OnCompletedRequest);
    static FString GetAllMemberRanks(const FLootLockerPlayerData& PlayerData, const FLootLockerGetAllMemberRanksRequest& GetAllMemberRanksRequests, const FLootLockerGetAllMemberRanksResponseDelegate& OnCompletedRequest);
    static FString GetLeaderboardDetails(const FLootLockerPlayerData& PlayerData, const FString& LeaderboardKey, const FLootLockerLeaderboardDetailsResponseDelegate& OnCompletedRequest);
};
