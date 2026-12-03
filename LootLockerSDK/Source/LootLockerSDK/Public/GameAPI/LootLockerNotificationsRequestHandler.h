// Copyright (c) 2021 LootLocker

#pragma once


#include "CoreMinimal.h"
#include "Dom/JsonObject.h"
#include "LootLockerResponse.h"
#include "LootLockerPlayerData.h"
#include "GameAPI/LootLockerItemRequestHandler.h"
#include "LootLockerNotificationsRequestHandler.generated.h"

//==================================================
// Enum Definitions
//==================================================

/// @addtogroup Notifications
/// @{
UENUM(BlueprintType, Category = "LootLocker")
/**
 * Enum of the different available priorities for notifications
 */
enum class ELootLockerNotificationPriority : uint8
{
    low = 0,
    medium = 1,
    high = 2,
    emergency = 3,
};
/// @}

/// @addtogroup Notifications
/// @{
UENUM(BlueprintType, Category = "LootLocker")
/**
 * Enum of the different available sources for notifications
 */
enum class ELootLockerNotificationSource : uint8
{
    triggers = 0,
    purchasing_steam_store = 1,
    purchasing_apple_app_store = 2,
    purchasing_google_play_store = 3,
    purchasing_lootlocker_store = 4,
    twitch_drop = 5,
    lootlocker_console = 6,
    lootlocker_server_api = 7,
    lootlocker_admin_api = 8,
    magic_triggers = 9,
    purchasing_playstation_store = 10,
    purchasing_stripe_store = 11,
    purchasing_epic_games_store = 12,
    leaderboard_reward = 13,
    reward_campaign = 14,
    rewards_grant = 15,
    referral = 16,
    unknown = 17,
};
/// @}

/// @addtogroup Notifications
/// @{
UENUM(BlueprintType, Category = "LootLocker")
/**
 * Enum of the different types of values that can be in the notification body. Use this to know how to parse the body.
 */
enum class ELootLockerNotificationContentBodyType : uint8
{
    none = 0,
    null = 1,
    reward = 2,
    json_string = 3,
    json_integer = 4,
    json_decimal = 5,
    json_bool = 6,
    json_object = 7,
    json_array = 8,
    json_array_string = 9,
    json_array_integer = 10,
    json_array_decimal = 11,
    json_array_bool = 12,
    json_array_object = 13,
    unknown = 14,
};
/// @}

/// @addtogroup Notifications
/// @{
UENUM(BlueprintType, Category = "LootLocker")
/**
 * Enum of the different kinds of notification bodies possible, use this to figure out how to parse the notification body
 */
enum class ELootLockerNotificationContentRewardKind : uint8
{
    group = 0,
    currency = 1,
    asset = 2,
    progression_reset = 3,
    progression_points = 4,
    item_template = 5,
};
/// @}

/// @addtogroup Notifications
/// @{
UENUM(BlueprintType, Category = "LootLocker")
/**
 * Enum for custom notification filtering
 */
enum class ELootLockerCustomNotificationFiltering : uint8
{
    All = 0,
    Custom_only = 1,
    LootLocker_only = 2,
};
/// @}

//==================================================
// Static String Definitions
//==================================================

/**
 * Set of static string definitions to use for matching in different Notification contexts
 */
struct LOOTLOCKERSDK_API LootLockerNotificationsStaticStrings
{
    /**
     * Possible types of notifications
     */
    struct LOOTLOCKERSDK_API NotificationTypes
    {
        static const FString PullRewardAcquired;
    };

    /**
     * Possible sources for notifications
     */
    struct LOOTLOCKERSDK_API NotificationSources
    {
        static const FString Triggers;
        struct LOOTLOCKERSDK_API Purchasing
        {
            static const FString SteamStore;
            static const FString AppleAppStore;
            static const FString GooglePlayStore;
            static const FString LootLocker;
            static const FString PlaystationStore;
            static const FString StripeStore;
            static const FString EpicGamesStore;
        };
        static const FString TwitchDrop;
        static const FString LootLockerConsole;
        static const FString LootLockerServerApi;
        static const FString LootLockerAdminApi;
        static const FString MagicTriggers;
        static const FString LeaderboardReward;
        static const FString RewardCampaign;
        static const FString RewardsGrant;
        static const FString Referral;
        /**
         * Not a source emitted by the backend. Used as the SourceEnum value for notifications whose source string the SDK does not recognise.
         */
        static const FString Unknown;
    };

    /**
     * The standard context keys to expect for different notification sources
     */
    struct LOOTLOCKERSDK_API StandardContextKeys
    {
        /**
         * Standard context keys to expect when source is triggers
         */
        struct LOOTLOCKERSDK_API Triggers
        {
            static const FString Id;
            static const FString Key;
            static const FString Limit;
        };

        /**
         * Standard context keys to expect when source is purchasing
         */
        struct LOOTLOCKERSDK_API Purchasing
        {
            /**
             * Standard context keys to expect when source is purchasing from the Steam store
             */
            struct LOOTLOCKERSDK_API SteamStore
            {
                static const FString CatalogId;
                static const FString CatalogItemId;
                static const FString EntitlementId;
                static const FString CharacterId;
            };
            /**
             * Standard context keys to expect when source is purchasing from the Apple app store
             */
            struct LOOTLOCKERSDK_API AppleAppStore
            {
                static const FString CatalogId;
                static const FString CatalogItemId;
                static const FString TransactionId;
            };
            /**
             * Standard context keys to expect when source is purchasing from the GooglePlay store
             */
            struct LOOTLOCKERSDK_API GooglePlayStore
            {
                static const FString CatalogId;
                static const FString CatalogItemId;
                static const FString ProductId;
            };
            /**
             * Standard context keys to expect when source is purchasing from LootLocker
             */
            struct LOOTLOCKERSDK_API LootLocker
            {
                static const FString CatalogId;
                static const FString CatalogItemId;
            };
            /**
             * Standard context keys to expect when source is purchasing from the PlayStation store
             */
            struct LOOTLOCKERSDK_API PlaystationStore
            {
                static const FString CatalogId;
                static const FString CatalogItemId;
                static const FString TransactionId;
                static const FString EntitlementLabel;
            };
            /**
             * Standard context keys to expect when source is purchasing from the Stripe store
             */
            struct LOOTLOCKERSDK_API StripeStore
            {
                static const FString CatalogItemId;
                static const FString EntitlementId;
            };
            /**
             * Standard context keys to expect when source is purchasing from the Epic Games store
             */
            struct LOOTLOCKERSDK_API EpicGamesStore
            {
                static const FString CatalogId;
                static const FString CatalogItemId;
                static const FString EpicEntitlementId;
            };
        };
        /**
         * Standard context keys to expect when source is a leaderboard reward
         */
        struct LOOTLOCKERSDK_API LeaderboardReward
        {
            static const FString LeaderboardId;
            static const FString PlayerPublicId;
        };
        /**
         * Standard context keys to expect when source is a reward campaign
         */
        struct LOOTLOCKERSDK_API RewardCampaign
        {
            static const FString GiveawayId;
            static const FString RewardId;
        };
        /**
         * Standard context keys to expect when source is a rewards grant
         */
        struct LOOTLOCKERSDK_API RewardsGrant
        {
            static const FString ItemTemplateId;
            static const FString TemplateName;
            static const FString RequestedCount;
            static const FString GrantedCount;
            static const FString Source;
        };
        /**
         * Standard context keys to expect when source is a Twitch Drop
         */
        struct LOOTLOCKERSDK_API TwitchDrop
        {
            static const FString TwitchRewardId;
        };
    };
};

/**
 * Blueprint exposure of the set of static string definitions to use for matching in different Notification contexts
 */
UCLASS(Blueprintable)
class LOOTLOCKERSDK_API ULootLockerStaticNotificationStringBlueprintCallables : public UObject
{
    GENERATED_BODY()
public:
    ULootLockerStaticNotificationStringBlueprintCallables() {};

    /**
     * Static String for use in Notifications -- Matching Notification type Pull Reward Acquired
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Types")
    static FString GetTypePullRewardAcquiredString() { return LootLockerNotificationsStaticStrings::NotificationTypes::PullRewardAcquired; };
    /**
     * Static String for use in Notifications -- Matching Notification source Triggers
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Triggers")
    static FString GetNotificationsSourceTriggersString() { return LootLockerNotificationsStaticStrings::NotificationSources::Triggers; };
    /**
     * Static String for use in Notifications -- Matching Notification source Purchasing SteamStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Purchasing")
    static FString GetNotificationsSourcePurchasingSteamStoreString() { return LootLockerNotificationsStaticStrings::NotificationSources::Purchasing::SteamStore; };
    /**
     * Static String for use in Notifications -- Matching Notification source Purchasing AppleAppStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Purchasing")
    static FString GetNotificationsSourcePurchasingAppleAppStoreString() { return LootLockerNotificationsStaticStrings::NotificationSources::Purchasing::AppleAppStore; };
    /**
     * Static String for use in Notifications -- Matching Notification source Purchasing GooglePlayStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Purchasing")
    static FString GetNotificationsSourcePurchasingGooglePlayStoreString() { return LootLockerNotificationsStaticStrings::NotificationSources::Purchasing::GooglePlayStore; };
    /**
     * Static String for use in Notifications -- Matching Notification source Purchasing LootLocker
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Purchasing")
    static FString GetNotificationsSourcePurchasingLootLockerString() { return LootLockerNotificationsStaticStrings::NotificationSources::Purchasing::LootLocker; };
    /**
     * Static String for use in Notifications -- Matching Notification source Twitch Drop
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Twitch Drop")
    static FString GetNotificationsSourceTwitchDropString() { return LootLockerNotificationsStaticStrings::NotificationSources::TwitchDrop; };
    /**
     * Static String for use in Notifications -- Matching Notification source LootLocker Console
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | LootLocker Console")
    static FString GetNotificationsSourceLootLockerConsoleString() { return LootLockerNotificationsStaticStrings::NotificationSources::LootLockerConsole; };
    /**
     * Static String for use in Notifications -- Matching Notification source LootLocker Server API
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | LootLocker Server API")
    static FString GetNotificationsSourceLootLockerServerAPIString() { return LootLockerNotificationsStaticStrings::NotificationSources::LootLockerServerApi; };
    /**
     * Static String for use in Notifications -- Matching Notification source Magic Triggers
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Magic Triggers")
    static FString GetNotificationsSourceMagicTriggersString() { return LootLockerNotificationsStaticStrings::NotificationSources::MagicTriggers; };
    /**
     * Static String for use in Notifications -- Matching Notification source Purchasing PlaystationStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Purchasing")
    static FString GetNotificationsSourcePurchasingPlaystationStoreString() { return LootLockerNotificationsStaticStrings::NotificationSources::Purchasing::PlaystationStore; };
    /**
     * Static String for use in Notifications -- Matching Notification source Purchasing StripeStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Purchasing")
    static FString GetNotificationsSourcePurchasingStripeStoreString() { return LootLockerNotificationsStaticStrings::NotificationSources::Purchasing::StripeStore; };
    /**
     * Static String for use in Notifications -- Matching Notification source Purchasing EpicGamesStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Purchasing")
    static FString GetNotificationsSourcePurchasingEpicGamesStoreString() { return LootLockerNotificationsStaticStrings::NotificationSources::Purchasing::EpicGamesStore; };
    /**
     * Static String for use in Notifications -- Matching Notification source Leaderboard Reward
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Leaderboard Reward")
    static FString GetNotificationsSourceLeaderboardRewardString() { return LootLockerNotificationsStaticStrings::NotificationSources::LeaderboardReward; };
    /**
     * Static String for use in Notifications -- Matching Notification source Reward Campaign
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Reward Campaign")
    static FString GetNotificationsSourceRewardCampaignString() { return LootLockerNotificationsStaticStrings::NotificationSources::RewardCampaign; };
    /**
     * Static String for use in Notifications -- Matching Notification source Rewards Grant
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Rewards Grant")
    static FString GetNotificationsSourceRewardsGrantString() { return LootLockerNotificationsStaticStrings::NotificationSources::RewardsGrant; };
    /**
     * Static String for use in Notifications -- Matching Notification source Referral
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Referral")
    static FString GetNotificationsSourceReferralString() { return LootLockerNotificationsStaticStrings::NotificationSources::Referral; };
    /**
     * Static String for use in Notifications -- Matching Notification source Unknown
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Sources | Unknown")
    static FString GetNotificationsSourceUnknownString() { return LootLockerNotificationsStaticStrings::NotificationSources::Unknown; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Triggers
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Triggers")
    static FString GetStandardTriggersContextKeyIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Triggers::Id; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Triggers
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Triggers")
    static FString GetStandardTriggersContextKeyKeyString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Triggers::Key; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Triggers
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Triggers")
    static FString GetStandardTriggersContextKeyLimitString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Triggers::Limit; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.SteamStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | SteamStore")
    static FString GetStandardPurchasingSteamStoreContextKeyCatalogIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::SteamStore::CatalogId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.SteamStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | SteamStore")
    static FString GetStandardPurchasingSteamStoreContextKeyCatalogItemIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::SteamStore::CatalogItemId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.SteamStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | SteamStore")
    static FString GetStandardPurchasingSteamStoreContextKeyEntitlementIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::SteamStore::EntitlementId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.SteamStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | SteamStore")
    static FString GetStandardPurchasingSteamStoreContextKeyCharacterIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::SteamStore::CharacterId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.AppleAppStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | AppleAppStore")
    static FString GetStandardPurchasingAppleAppStoreContextKeyCatalogIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::AppleAppStore::CatalogId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.AppleAppStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | AppleAppStore")
    static FString GetStandardPurchasingAppleAppStoreContextKeyCatalogItemIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::AppleAppStore::CatalogItemId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.AppleAppStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | AppleAppStore")
    static FString GetStandardPurchasingAppleAppStoreContextKeyTransactionIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::AppleAppStore::TransactionId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.GooglePlayStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | GooglePlayStore")
    static FString GetStandardPurchasingGooglePlayStoreContextKeyCatalogIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::GooglePlayStore::CatalogId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.GooglePlayStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | GooglePlayStore")
    static FString GetStandardPurchasingGooglePlayStoreContextKeyCatalogItemIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::GooglePlayStore::CatalogItemId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.GooglePlayStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | GooglePlayStore")
    static FString GetStandardPurchasingGooglePlayStoreContextKeyProductIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::GooglePlayStore::ProductId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.LootLocker
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | LootLocker")
    static FString GetStandardPurchasingLootLockerContextKeyCatalogIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::LootLocker::CatalogId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.LootLocker
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | LootLocker")
    static FString GetStandardPurchasingLootLockerContextKeyCatalogItemIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::LootLocker::CatalogItemId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.PlaystationStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | PlaystationStore")
    static FString GetStandardPurchasingPlaystationStoreContextKeyCatalogIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::PlaystationStore::CatalogId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.PlaystationStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | PlaystationStore")
    static FString GetStandardPurchasingPlaystationStoreContextKeyCatalogItemIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::PlaystationStore::CatalogItemId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.PlaystationStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | PlaystationStore")
    static FString GetStandardPurchasingPlaystationStoreContextKeyTransactionIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::PlaystationStore::TransactionId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.PlaystationStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | PlaystationStore")
    static FString GetStandardPurchasingPlaystationStoreContextKeyEntitlementLabelString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::PlaystationStore::EntitlementLabel; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.StripeStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | StripeStore")
    static FString GetStandardPurchasingStripeStoreContextKeyCatalogItemIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::StripeStore::CatalogItemId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.StripeStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | StripeStore")
    static FString GetStandardPurchasingStripeStoreContextKeyEntitlementIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::StripeStore::EntitlementId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.EpicGamesStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | EpicGamesStore")
    static FString GetStandardPurchasingEpicGamesStoreContextKeyCatalogIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::EpicGamesStore::CatalogId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.EpicGamesStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | EpicGamesStore")
    static FString GetStandardPurchasingEpicGamesStoreContextKeyCatalogItemIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::EpicGamesStore::CatalogItemId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Purchasing.EpicGamesStore
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | EpicGamesStore")
    static FString GetStandardPurchasingEpicGamesStoreContextKeyEpicEntitlementIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::Purchasing::EpicGamesStore::EpicEntitlementId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Leaderboard Reward
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Leaderboard Reward")
    static FString GetStandardLeaderboardRewardContextKeyLeaderboardIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::LeaderboardReward::LeaderboardId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Leaderboard Reward
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Leaderboard Reward")
    static FString GetStandardLeaderboardRewardContextKeyPlayerPublicIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::LeaderboardReward::PlayerPublicId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Reward Campaign
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Reward Campaign")
    static FString GetStandardRewardCampaignContextKeyGiveawayIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::RewardCampaign::GiveawayId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Reward Campaign
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Reward Campaign")
    static FString GetStandardRewardCampaignContextKeyRewardIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::RewardCampaign::RewardId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Rewards Grant
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Rewards Grant")
    static FString GetStandardRewardsGrantContextKeyItemTemplateIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::RewardsGrant::ItemTemplateId; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Rewards Grant
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Rewards Grant")
    static FString GetStandardRewardsGrantContextKeyTemplateNameString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::RewardsGrant::TemplateName; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Rewards Grant
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Rewards Grant")
    static FString GetStandardRewardsGrantContextKeyRequestedCountString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::RewardsGrant::RequestedCount; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Rewards Grant
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Rewards Grant")
    static FString GetStandardRewardsGrantContextKeyGrantedCountString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::RewardsGrant::GrantedCount; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Rewards Grant
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Rewards Grant")
    static FString GetStandardRewardsGrantContextKeySourceString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::RewardsGrant::Source; };
    /**
     * Static String for use in Notification contexts -- Standard Context Key for Twitch Drops
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Static Strings | Notifications | Standard Context Keys | Purchasing | LootLocker")
    static FString GetStandardTwitchDropContextKeyTwitchRewardIdString() { return LootLockerNotificationsStaticStrings::StandardContextKeys::TwitchDrop::TwitchRewardId; };
};

//==================================================
// Data Type Definitions
//==================================================

struct FLootLockerNotificationIdentifyingValueLookupStruct
{
    FString IdentifyingContextKey = "";
    FString NotificationULID = "";
    int NotificationArrayIndex = -1;
};

/**
 * Holds a single key-value context entry attached to a notification's content.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationContextEntry
{
    GENERATED_BODY()
    /**
      The key for this context entry
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Key = "";
    /**
      The value of this context entry
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Value = "";
};

/**
 * Holds the display details of a currency referenced in a notification reward, including its name, short code, amount, and ULID.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardCurrencyDetails
{
    GENERATED_BODY()
    /**
      The name of the Currency.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
      The code of the Currency.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Code = "";
    /**
      The amount of the Currency.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Amount = "";
    /**
      The ID of the Currency.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Id = "";
};

/**
 * Represents a currency reward in a notification, linking the reward to a currency amount and its currency details.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardCurrency
{
    GENERATED_BODY()
    /**
      The date the Currency reward was created.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Created_at = FDateTime(0);
    /**
      The date the Currency reward was last updated.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Updated_at = FDateTime(0);
    /**
      The amount of Currency to be rewarded.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Amount = "";
    /**
      The details on the Currency.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardCurrencyDetails Details;
    /**
      The ID of a reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Reward_id = "";
    /**
      The ID of the Currency.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Currency_id = "";
};

/**
 * Holds the display details of a progression referenced in a progression-points notification reward, including its key, name, ULID, and point amount.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardProgressionDetails
{
    GENERATED_BODY()
    /**
      The key of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Key = "";
    /**
      The name of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
      The amount of Progression Points to be rewarded.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Amount = 0;
    /**
      The ID of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Id = "";
};

/**
 * Represents a progression-points reward in a notification, linking the reward to a progression and the number of points to be granted.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardProgression
{
    GENERATED_BODY()
    /**
      The date the Progression Points reward was created.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Created_at = FDateTime(0);
    /**
      The date the Progression Points was last updated.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Updated_at = FDateTime(0);
    /**
      The details of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardProgressionDetails Details;
    /**
      The amount of Progression Points to be rewarded.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Amount = 0;
    /**
      The ID of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Progression_id = "";
    /**
      The ID of the reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Reward_id = "";
};

/**
 * Holds the display details of a progression referenced in a progression-reset notification reward, identified by key, name, and ULID.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardProgressionResetDetails
{
    GENERATED_BODY()
    /**
      The key of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Key = "";
    /**
      The name of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
      The ID of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Id = "";
};

/**
 * Represents a progression-reset reward in a notification, linking the reward to the affected progression.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardProgressionReset
{
    GENERATED_BODY()
    /**
      The date the Progression Reset reward was created.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Created_at = FDateTime(0);
    /**
      The date the Progression Reset reward was last updated.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Updated_at = FDateTime(0);
    /**
      The details of the Progression reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardProgressionResetDetails Details;
    /**
      The ID of the Progression.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Progression_id = "";
    /**
      The ID of the reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Reward_id = "";
};

/**
 * Holds the display details of an asset referenced in a notification reward, including its name, thumbnail URL, ULID, legacy numeric id, and optional variation or rental option information.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardAssetDetails
{
    GENERATED_BODY()
    /**
      The name of the Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
      The url to the thumbnail, will be null if it's not set in the LootLocker console.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Thumbnail = "";
    /**
      The name of the Variation Asset, will be null if it's not a Variation Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Variation_name = "";
    /**
      The name of the Rental Asset, will be null if it's not a Variation Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Rental_option_name = "";
    /**
      The ID of the Variation, will be 0 if it's not a Variation Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Variation_id = 0;
    /**
      The ID of the rental option, will be 0 if it's not a Rental Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Rental_option_id = 0;
    /**
      The ID of the Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Legacy_id = 0;
    /**
      the ULID of the Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Id = "";
};

/**
 * Holds the display details of an item template referenced in a notification reward.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardItemTemplateDetails
{
    GENERATED_BODY()
    /**
      The name of the Item Template.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";
    /**
      The type of the item (instanced or stackable).
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
        ELootLockerItemType Item_type = ELootLockerItemType::None;
    /**
      True if the item can be consumed by the player.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Consumable = false;
    /**
      The ULID of the Item Template.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Id = "";
};

/**
 * Represents an item template reward in a notification.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardItemTemplate
{
    GENERATED_BODY()
    /**
      The date the Item Template reward was created.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Created_at = FDateTime(0);
    /**
      The details on the Item Template.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardItemTemplateDetails Details;
    /**
      The ID of the Item Template.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Item_template_id = "";
    /**
      The number of items granted from this template.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Count = 0;
    /**
      The ID of the reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Reward_id = "";
};

/**
 * Represents an asset reward in a notification, linking the reward to an asset and its optional variation or rental option.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardAsset
{
    GENERATED_BODY()
    /**
      The date the Asset reward was created.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Created_at = FDateTime(0);
    /**
      The date the Asset reward was last updated.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Updated_at = FDateTime(0);
    /**
      The details on the Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardAssetDetails Details;
    /**
      The Asset variation ID, will be 0 if it's not a variation.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Asset_variation_id = 0;
    /**
      The Asset rental option ID, will be 0 if it's not a rental.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Asset_rental_option_id = 0;
    /**
      The ID of the Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    int Asset_id = 0;
    /**
      The ID of the reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Reward_id = "";
    /**
      The ULID of the Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Asset_ulid = "";
    /**
      The IDs of the Asset Instances that were granted. Will be empty if the reward did not result
      in any asset instance grants. For multi-quantity purchases all granted instance IDs are listed.
      For group rewards each nested asset entry carries its own Asset_instance_ids.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<int64> Asset_instance_ids;
};

/**
 * Holds one member reward within a notification group reward, identified by kind, with the relevant reward type's data populated.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationGroupRewardAssociations
{
    GENERATED_BODY()
    /**
      The kind of reward, (asset / currency / progression points / progression reset). Note that a group is not allowed to contain another group
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerNotificationContentRewardKind Kind = ELootLockerNotificationContentRewardKind::asset;
    /**
      The details on the Currency.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardCurrency Currency;
    /**
      The details on the Asset.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardAsset Asset;
    /**
      The Progression Reset reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardProgressionReset Progression_reset;
    /**
      The Progression Points reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardProgression Progression_points;
    /**
      The Item Template reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardItemTemplate Item_template;
};

/**
 * Represents a group reward in a notification, bundling multiple reward-type associations under a shared name and description.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationRewardGroup
{
    GENERATED_BODY()
    /**
      The date the Group reward was created.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Created_at = FDateTime(0);

    /**
      The name of the Group.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Name = "";

    /**
      The description of the Group.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Description = "";

    /**
      Associations for the Group reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerNotificationGroupRewardAssociations> Associations;

    /**
      The ID of the reward.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Reward_id = "";
};

/**
 * Holds the full reward body of a notification's content, with the active reward type determined by the Kind field.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationContentRewardBody
{
    GENERATED_BODY()
    /**
      The kind of notification body this contains. Use it to know which field in this object will be populated. If the kind is asset for example, the asset field will be populated, the rest will be null.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerNotificationContentRewardKind Kind = ELootLockerNotificationContentRewardKind::asset;
    /**
      The Group reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardGroup Group;
    /**
      The currency reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardCurrency Currency;
    /**
      The Asset reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardAsset Asset;
    /**
      The Progression Reset reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardProgressionReset Progression_reset;
    /**
      The Progression Points reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardProgression Progression_points;
    /**
      The Item Template reward, will be null if the reward is of another type.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationRewardItemTemplate Item_template;
};

/**
 * Holds the content of a notification, including context key-value pairs, body type hint, and helper methods for parsing the body into typed values or reward objects.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotificationContent
{
    GENERATED_BODY()
    /**
      The context for this content. This is a set of key value pairs that hold additional context information about this notification.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerNotificationContextEntry> Context;
    /**
      The context for this content. This is a set of key value pairs that hold additional context information about this notification.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TMap<FString, FString> ContextAsDictionary;
    /**
      The key from the context that will most likely help in identifying this notification
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString IdentifyingContextKey = "";
    /**
      The interpreted type of the content body. Use this as a hint on how to parse the body.
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerNotificationContentBodyType BodyType = ELootLockerNotificationContentBodyType::unknown;
    /**
      The body for this notification content as a json string, use the dedicated methods to parse this
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString BodyAsJsonString = "";
    /**
      The body for this notification content as a json value, use the dedicated methods to parse this
     */
    TSharedPtr<FJsonValue> BodyAsJsonValue;

    /**
     Get the body as a String. Returns true if body could be parsed in which case Output contains the string body untouched, returns false if parsing failed.
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsString(FString& Output) const;
    /**
     Get the body as a float. Returns true if body could be parsed in which case Output contains the float, returns false if parsing failed which can happen if the body is not numeric, the conversion under or overflows, or the string body precision is larger than can be dealt within a float.
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsFloat(float& Output) const;
    /**
     Get the body as an integer. TReturns true if body could be parsed in which case Output contains the int, returns false if parsing failed which can happen if
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsInteger(int& Output) const;
    /**
     Get the body as a boolean. Returns true if body could be parsed in which case Output contains the bool, returns false if parsing failed which can happen if the string is not a convertible to a boolean (those are for example "0", "1", "true", "False", "yes", "NO", etc).
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsBool(bool& Output) const;
    /**
     Get the body as a String. Returns true if body could be parsed in which case Output contains the string body untouched, returns false if parsing failed.
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsStringArray(TArray<FString>& Output) const;
    /**
     Get the body as a float. Returns true if body could be parsed in which case Output contains the float, returns false if parsing failed which can happen if the body is not numeric, the conversion under or overflows, or the string body precision is larger than can be dealt within a float.
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsFloatArray(TArray<float>& Output) const;
    /**
     Get the body as an integer. TReturns true if body could be parsed in which case Output contains the int, returns false if parsing failed which can happen if
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsIntegerArray(TArray<int>& Output) const;
    /**
     Get the body as a boolean. Returns true if body could be parsed in which case Output contains the bool, returns false if parsing failed which can happen if the string is not a convertible to a boolean (those are for example "0", "1", "true", "False", "yes", "NO", etc).
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsBoolArray(TArray<bool>& Output) const;
    /**
     Get the body as an unparsed json body. Returns true if body could be found in which case Output contains the JsonValue, returns false if the body field was not present.
     */
    LOOTLOCKERSDK_API bool TryGetRawValue(TSharedPtr<FJsonValue>& Output) const;
    /**
     Get the body as a Json Object. Returns true if body could be parsed in which case Output contains the Json Object, returns false if parsing failed which can happen if the body is not a valid json object string.
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsJsonObject(TSharedPtr<FJsonObject>& Output) const;
    /**
     Get the body as a Json Array. Returns true if body could be parsed in which case Output contains the Json Array, returns false if parsing failed which can happen if the body is not a valid json array string
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsJsonArray(TArray<TSharedPtr<FJsonValue>>& Output) const;
    /**
     Get the body as a LootLockerNotificationContentBody object. Returns true if body could be parsed in which case Output contains the FLootLockerMetadataBase64Value, returns false if parsing failed.
     */
    LOOTLOCKERSDK_API bool TryGetContentBodyAsRewardNotification(FLootLockerNotificationContentRewardBody& Output) const;
};

/**
 * Represents a full notification record for a player, including its type, priority, source, content, read state, and lifecycle timestamps.
*/
USTRUCT(BlueprintType)
struct FLootLockerNotification
{
    GENERATED_BODY()
    /**
      The time that this notification was created
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FDateTime Created_at = FDateTime(0);
    /**
      At what time that this notification expires, after this time, the notification is no longer returned
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Expiration_date = "";
    /**
      The time that this notification was read. Will be empty if the notification has not been read
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Read_at = "";
    /**
      The type of this notification, if this is a custom notification then this is set by the sender of the notification and must match pattern ^[a-z_-]+\.[a-z_-]+\.[a-z_-]+$
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Notification_type = "";
    /**
      The priority of this notification (default: medium)
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerNotificationPriority Priority = ELootLockerNotificationPriority::medium;
    /**
      The originating source of this notification (for example, did it originate from a purchase, a leaderboard reward, or a trigger?)
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Source = "";
    /**
      The originating source of this notification (for example, did it originate from a purchase, a leaderboard reward, or a trigger?) packaged in an enum
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    ELootLockerNotificationSource SourceEnum = ELootLockerNotificationSource::triggers;
    /**
      The actual content of this notification
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerNotificationContent Content;
    /**
      The id of the notification, use this when marking as read
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Id = "";
    /**
      The id of the player that this notification is for
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FString Player_id = "";
    /**
      Whether this notification has been read or not
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Read = false;
    /**
      Whether this notification is a custom notification (custom defined by this game) or not (default defined by LootLocker)
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    bool Custom = false;
};

//==================================================
// Request Definitions
//==================================================

/**
 * Request to mark a list of notifications as read by their identifiers.
 */
USTRUCT(BlueprintType, Category="LootLocker")
struct FLootLockerReadNotificationsRequest
{
    GENERATED_BODY()
    /**
     * List of ids of the notifications to mark as read
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FString> Notifications;
};

//==================================================
// Response Definitions
//==================================================

/**
 * Response from marking notifications as read, containing only base response status unless errors occurred.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerReadNotificationsResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    // Empty unless there are errors
};

/**
 * Response containing a paginated list of notifications for the player, with a lookup helper for finding notifications by their identifying context value.
 */
USTRUCT(BlueprintType, Category = "LootLocker")
struct FLootLockerListNotificationsResponse : public FLootLockerResponse
{
    GENERATED_BODY()
    /**
     * List of the requested notifications according to pagination settings
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    TArray<FLootLockerNotification> Notifications;
    /**
     * Pagination data for this set of notifications
     */
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "LootLocker")
    FLootLockerExtendedIndexBasedPagination Pagination;

    void PopulateConvenienceStructures();

    /**
    * Get notifications by their identifying value. The out is an array because many notifications are not unique. For example triggers that can be triggered multiple times.
    * For Triggers the identifying value is the key of the trigger
    * For Google Play Store purchases it is the product id
    * For Apple App Store purchases it is the transaction id
    * For LootLocker virtual purchases it is the catalog item id
    * For Twitch Drops it is the Twitch reward id
    * For PlayStation Store purchases it is the transaction id
    * For Stripe Store purchases it is the entitlement id
    * For Epic Games Store purchases it is the Epic entitlement id
    * For Leaderboard rewards it is the leaderboard id
    * For Reward Campaigns it is the giveaway id
    * For Rewards grants it is the item template id
    * For Magic Triggers there is no source specific identifying context key, so the identifying value is the Notification type
    * For custom notifications (notifications with the field Custom = true and with the source being either LootLocker Console or LootLocker Server API) the content of the notification is defined by the sender, so the identifying value is simply the Notification type matching the pattern ^[a-z0-9_-]+\.[a-z0-9_-]+\.[a-z0-9_-]+$
    * For notifications whose source is not recognised by the SDK the SourceEnum is set to unknown and no identifying value is registered
    * 
    * @param IdentifyingValue The identifying value of the notification you want to fetch.
    * @param OutNotifications A list of notifications that were found for the given identifying value or null if none were found.
    * @returns True if notifications were found for the identifying value. False if notifications couldn't be found for this value or if the underlying lookup table is corrupt.
    */
    bool TryGetNotificationsByIdentifyingValue(const FString& IdentifyingValue, TArray<FLootLockerNotification>& OutNotifications) const;

private:
    TMap<FString, TArray<FLootLockerNotificationIdentifyingValueLookupStruct>> NotificationLookupTable;
};

//==================================================
// Delegate Definitions
//==================================================
/// @addtogroup Notifications
/// @{
/**
 * C++ response delegate for handling List Notifications Responses
 */
DECLARE_DELEGATE_OneParam(FLootLockerListNotificationsResponseDelegate, FLootLockerListNotificationsResponse);
/**
 * C++ response delegate for handling read notifications response
 */
DECLARE_DELEGATE_OneParam(FLootLockerReadNotificationsResponseDelegate, FLootLockerReadNotificationsResponse);


//==================================================
// API Class Definition
//==================================================

/// @}
UCLASS()
class LOOTLOCKERSDK_API ULootLockerNotificationsRequestHandler : public UObject
{
    GENERATED_BODY()
public:
    ULootLockerNotificationsRequestHandler() {};

    static FString ListNotificationsWithDefaultParameters(const FLootLockerPlayerData& PlayerData, const FLootLockerListNotificationsResponseDelegate& OnComplete);
    static FString ListNotifications(const FLootLockerPlayerData& PlayerData, bool ShowRead, const FString& OfType, const FString& WithSource, ELootLockerCustomNotificationFiltering CustomNotificationsFilter, int PerPage, int Page, const FLootLockerListNotificationsResponseDelegate& OnComplete);
    static FString ListNotifications(const FLootLockerPlayerData& PlayerData, ELootLockerNotificationPriority WithPriority, bool ShowRead, const FString& OfType, const FString& WithSource, ELootLockerCustomNotificationFiltering CustomNotificationsFilter, int PerPage, int Page, const FLootLockerListNotificationsResponseDelegate& OnComplete);
    static FString MarkNotificationsAsRead(const FLootLockerPlayerData& PlayerData, const TArray<FString>& NotificationIDs, const FLootLockerReadNotificationsResponseDelegate& OnComplete);
    static FString MarkAllNotificationsAsRead(const FLootLockerPlayerData& PlayerData, const FLootLockerReadNotificationsResponseDelegate& OnComplete);
private:
    static FString ListNotifications(const FLootLockerPlayerData& PlayerData, const TMultiMap<FString, FString>& QueryParams, const FLootLockerListNotificationsResponseDelegate& OnComplete);
};
