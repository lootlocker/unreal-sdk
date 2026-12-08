// Copyright (c) 2021 LootLocker

#pragma once

#include "CoreMinimal.h"
#include "LootLockerPlayerData.h"
#include "GameAPI/LootLockerAssetInstancesRequestHandler.h"
#include "GameAPI/LootLockerAssetsRequestHandler.h"
#include "GameAPI/LootLockerAuthenticationRequestHandler.h"
#include "GameAPI/LootLockerBanRequestHandler.h"
#include "GameAPI/LootLockerBalanceRequestHandler.h"
#include "GameAPI/LootLockerBroadcastRequestHandler.h"
#include "GameAPI/LootLockerCatalogRequestHandler.h"
#include "GameAPI/LootLockerCharacterRequestHandler.h"
#include "GameAPI/LootLockerConnectedAccountsRequestHandler.h"
#include "GameAPI/LootLockerCurrencyRequestHandler.h"
#include "GameAPI/LootLockerPlatformKeyRequestHandler.h"
#include "GameAPI/LootLockerDropTablesRequestHandler.h"
#include "GameAPI/LootLockerEntitlementRequestHandler.h"
#include "GameAPI/LootLockerEquipmentRequestHandler.h"
#include "GameAPI/LootLockerReferralRequestHandler.h"
#include "GameAPI/LootLockerFollowersRequestHandler.h"
#include "GameAPI/LootLockerFriendsRequestHandler.h"
#include "GameAPI/LootLockerHeroRequestHandler.h"
#include "GameAPI/LootLockerIdentityRequestHandler.h"
#include "GameAPI/LootLockerItemRequestHandler.h"
#include "GameAPI/LootLockerLeaderboardRequestHandler.h"
#include "GameAPI/LootLockerLeaderboardArchiveRequestHandler.h"
#include "GameAPI/LootLockerMapsRequestHandler.h"
#include "GameAPI/LootLockerMessagesRequestHandler.h"
#include "GameAPI/LootLockerMetadataRequestHandler.h"
#include "GameAPI/LootLockerMiscellaneousRequestHandler.h"
#include "GameAPI/LootLockerPersistentStorageRequestHandler.h"
#include "GameAPI/LootLockerPlayerFilesRequestHandler.h"
#include "GameAPI/LootLockerPlayerRequestHandler.h"
#include "GameAPI/LootLockerProgressionsRequestHandler.h"
#include "GameAPI/LootLockerPublisherAccountRequestHandler.h"
#include "GameAPI/LootLockerPurchasesRequestHandler.h"
#include "GameAPI/LootLockerRemoteSessionRequestHandler.h"
#include "GameAPI/LootLockerSurveysRequestHandler.h"
#include "GameAPI/LootLockerTriggersRequestHandler.h"
#include "GameAPI/LootLockerUserGeneratedContentRequestHandler.h"
#include "GameAPI/LootLockerFeedbackRequestHandler.h"
#include "GameAPI/LootLockerNotificationsRequestHandler.h"
#include "GameAPI/LootLockerPlaytestsRequestHandler.h"
#include "LootLockerPresenceManager.h"
#include "LootLockerSessionOptionals.h"
#include "LootLockerManager.generated.h"
//==================================================
// General Response Delegates
//==================================================
/** Blueprint response delegate for basic LootLocker responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerDefaultResponseBP, FLootLockerResponse, Var);
/** Blueprint response delegate for general LootLocker API responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FResponseCallbackBP, FLootLockerResponse, Response);
/** Blueprint response delegate for standard LootLocker responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerResponseCallback, FLootLockerResponse, Response);
/** Blueprint response delegate for getting context information */
DECLARE_DYNAMIC_DELEGATE_OneParam(FContextDelegateBP, FLootLockerGetContextResponse, ContextsResponse);

//==================================================
// Authentication Delegates
//==================================================
/** Blueprint response delegate for authentication responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAuthResponseBP, FLootLockerAuthenticationResponse, Var);
/** Blueprint response delegate for Apple authentication session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAppleSessionResponseBP, FLootLockerAppleSessionResponse, Var);
/** Blueprint response delegate for Google authentication session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FGoogleSessionResponseBP, FLootLockerGoogleSessionResponse, Var);
/** Blueprint response delegate for Google Play Games authentication session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FGooglePlayGamesSessionResponseBP, FLootLockerGooglePlayGamesSessionResponse, Var);
/** Blueprint response delegate for Epic Games authentication session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FEpicSessionResponseBP, FLootLockerEpicSessionResponse, Var);
/** Blueprint response delegate for login responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerLoginResponseDelegateBP, FLootLockerLoginResponse, AuthVar);
/** Blueprint response delegate for session verification responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerVerifySessionResponseBP, FLootLockerWhiteLabelVerifySessionResponse, Response);
/** Blueprint response delegate for white label login and session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerWhiteLabelLoginAndSessionResponseDelegateBP, FLootLockerWhiteLabelLoginAndSessionResponse, Var);
/** Blueprint response delegate for white label sign up fields responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerSignUpFieldsResponseDelegateBP, FLootLockerWhiteLabelSignUpFieldsResponse, Response);
/** Blueprint response delegate for Apple Game Center authentication session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerAppleGameCenterSessionResponseBP, FLootLockerAppleGameCenterSessionResponse, Response);
/** Blueprint response delegate for Meta authentication session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerMetaSessionResponseBP, FLootLockerMetaSessionResponse, Var);
/** Blueprint response delegate for Discord authentication session responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FDiscordSessionResponseBP, FLootLockerDiscordSessionResponse, Var);
/** Blueprint response delegate for player ban status responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerBanStatusResponseBP, FLootLockerBanStatusResponse, Response);

//==================================================
// Connected Accounts Delegates
//==================================================
/**
 Blueprint response delegate for connecting a provider to an account
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerAccountConnectedResponseBP, FLootLockerAccountConnectedResponse, Response);
/**
 Blueprint response delegate for listing connected accounts
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListConnectedAccountsResponseBP, FLootLockerListConnectedAccountsResponse, Response);

//==================================================
// Remote Session Delegates
//==================================================
/**
 Blueprint response delegate for receiving the remote session lease information
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerLeaseRemoteSessionResponseDelegateBP, FLootLockerLeaseRemoteSessionResponse, Response);
/**
 Blueprint response delegate for receiving continual polling updates
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerRemoteSessionStatusPollingResponseDelegateBP, FLootLockerRemoteSessionStatusPollingResponse, Response);
/**
 Blueprint response delegate for receiving the finalized remote session data (whether successful or not)
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerStartRemoteSessionResponseDelegateBP, FLootLockerStartRemoteSessionResponse, Response);
/**
 Blueprint response delegate for receiving the refreshed remote session
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerRefreshRemoteSessionResponseDelegateBP, FLootLockerRefreshRemoteSessionResponse, Response);

//==================================================
// Player Delegates
//==================================================
/** Blueprint response delegate for getting current player information */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetCurrentPlayerInfoResponseBP, FLootLockerGetCurrentPlayerInfoResponse, Value);
/** Blueprint response delegate for listing player information */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListPlayerInfoResponseBP, FLootLockerListPlayerInfoResponse, Value);
/** Blueprint response delegate for player inventory responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPInventoryResponseBP, FLootLockerInventoryResponse, Value);
/** Blueprint response delegate for simple player inventory responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerSimpleInventoryResponseBP, FLootLockerSimpleInventoryResponse, Value);
/** Blueprint response delegate for listing item templates */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListItemTemplatesResponseBP, FLootLockerListItemTemplatesResponse, Value);
/** Blueprint response delegate for listing a player's items */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListPlayerInventoryItemsResponseBP, FLootLockerListPlayerInventoryItemsResponse, Value);
/** Blueprint response delegate for getting a single player item */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetPlayerInventoryItemResponseBP, FLootLockerGetPlayerInventoryItemResponse, Value);
/** Blueprint response delegate for consuming a player item */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerConsumePlayerInventoryItemResponseBP, FLootLockerConsumePlayerInventoryItemResponse, Value);
/** Blueprint response delegate for splitting a player item stack */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerSplitInventoryItemStackResponseBP, FLootLockerSplitInventoryItemStackResponse, Value);
/** Blueprint response delegate for merging player item stacks */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerMergeInventoryItemStacksResponseBP, FLootLockerMergeInventoryItemStacksResponse, Value);
/** Blueprint response delegate for player asset notification responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPAssetNotificationResponseBP, FLootLockerPlayerAssetNotificationResponse, Value);
/** Blueprint response delegate for player balance responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPBalanceResponseBP, FLootLockerBalanceResponse, Value);
/** Blueprint response delegate for player DLC responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPDlcResponseBP, FLootLockerDlcResponse, Value);
/** Blueprint response delegate for DLC check responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPCheckDLCsResponseBP, FLootLockerCheckDLCsResponse, Value);
/** Blueprint response delegate for player name responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPNameResponseBP, FLootLockerNameResponse, Value);
/** Blueprint response delegate for multiple player names responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPMultiplePlayerNamesBP, FLootLockerMultiplePlayersNamesResponse, Value);
/** Blueprint response delegate for multiple players platform IDs responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPMultiplePlayersPlatformIdsBP, FLootLockerMultiplePlayersPlatformIdsResponse, Value);

//==================================================
// Player Files Delegates
//==================================================
/** Blueprint response delegate for uploading player files */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerUploadFileBP, FLootLockerPlayerFileResponse, Response);
/** Blueprint response delegate for listing player files */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerFileListBP, FLootLockerFileListResponse, Response);
/** Blueprint response delegate for deleting player files */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerFileDeletedBP, FLootLockerResponse, Response);
/** Blueprint response delegate for listing file revisions */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerFileRevisionsBP, FLootLockerPlayerFileRevisionsResponse, Response);
/** Blueprint response delegate for getting a single file revision */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerFileContentBP, FLootLockerPlayerFileContentResponse, Response);

//==================================================
// Player Progression Delegates
//==================================================
/** Blueprint response delegate for player progression responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPlayerProgressionResponseBP, FLootLockerPlayerProgressionResponse, Response);
/** Blueprint response delegate for paginated player progressions responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPaginatedPlayerProgressionsResponseBP, FLootLockerPaginatedPlayerProgressionResponse, Response);
/** Blueprint response delegate for player progression with rewards responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPlayerProgressionWithRewardsResponseBP, FLootLockerPlayerProgressionWithRewardsResponse, Response);
/** Blueprint response delegate for deleting player progression */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerDeleteProgressionBP, FLootLockerResponse, Response);

//==================================================
// Hero Delegates
//==================================================
/** Blueprint response delegate for hero responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerHeroBP, FLootLockerHeroResponse, Response);
/** Blueprint response delegate for game hero list responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGameHeroListBP, FLootLockerGameHeroListResponse, Response);
/** Blueprint response delegate for hero list responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerHeroListBP, FLootLockerHeroListResponse, Response);
/** Blueprint response delegate for player hero responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPlayerHeroBP, FLootLockerPlayerHeroResponse, Response);
/** Blueprint response delegate for hero default responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLLHeroDefaultResponseBP, FLootLockerResponse, Response);
/** Blueprint response delegate for hero loadout responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FHeroLoadoutReseponseBP, FLootLockerHeroLoadoutResponse, Response);

//==================================================
// Character Delegates
//==================================================
/** Blueprint response delegate for character loadout responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPCharacterLoadoutResponseBP, FLootLockerCharacterLoadoutResponse, Var);
/** Blueprint response delegate for character default responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPCharacterDefaultResponseBP, FLootLockerResponse, Var);
/** Blueprint response delegate for listing character types responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPLootLockerListCharacterTypesResponseBP, FLootLockerListCharacterTypesResponse, Var);
/** Blueprint response delegate for listing player characters responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPLootLockerListPlayerCharactersResponseBP, FLootLockerListPlayerCharactersResponse, Var);

//==================================================
// Character Progression Delegates
//==================================================
/** Blueprint response delegate for character progression responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerCharacterProgressionResponseBP, FLootLockerCharacterProgressionResponse, Response);
/** Blueprint response delegate for paginated character progressions responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPaginatedCharacterProgressionsResponseBP, FLootLockerPaginatedCharacterProgressionResponse, Response);
/** Blueprint response delegate for character progression with rewards responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerCharacterProgressionWithRewardsResponseBP, FLootLockerCharacterProgressionWithRewardsResponse, Response);

//==================================================
// Persistent Storage Delegates
//==================================================
/** Blueprint response delegate for persistent storage items responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPersistentStorageItemsResponseDelegateBP, FLootLockerPersistentStorageItemsResponse, Response);
/** Blueprint response delegate for persistent storage item responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FPersistentStorageItemResponseDelegateBP, FLootLockerPersistentStorageItemResponse, Response);

//==================================================
// Asset Delegates
//==================================================
/** Blueprint response delegate for assets responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAssetsResponseDelegateBP, FLootLockerGetAssetsResponse, AssetsResponse);
/** Blueprint response delegate for asset bones responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAssetBonesResponseDelegateBP, FLootLockerGetAssetBonesResponse, AssetBonesResponse);
/** Blueprint response delegate for getting favourite asset indices responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FGetFavouriteAssetIndicesResponseDelegateBP, FLootLockerGetFavouriteAssetIndicesResponse, FavouriteAssetIndicesResponse);
/** Blueprint response delegate for universal assets responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FUniversalAssetResponseDelegateBP, FLootLockerUniversalAssetsResponse, UniversalAssetsResponse);
/** Blueprint response delegate for grant asset responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FGrantAssetResponseDelegateBP, FLootLockerGrantAssetResponse, Response);
/** Blueprint response delegate for listing simple assets responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FListSimpleAssetsResponseDelegateBP, FLootLockerListSimpleAssetsResponse, Response);

//==================================================
// Asset Instance Delegates
//==================================================
/** Blueprint response delegate for asset instance storage items responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAssetInstanceStorageItemsResponseDelegateBP, FLootLockerAssetInstanceStorageItemsResponse, Response);
/** Blueprint response delegate for asset instance storage item responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAssetInstanceStorageItemResponseDelegateBP, FLootLockerAssetInstanceStorageItemResponse, Response);
/** Blueprint response delegate for loot box content responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootBoxContentResponseDelegateBP, FLootLockerLootBoxContentResponse, Response);
/** Blueprint response delegate for opening loot box responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FOpenLootBoxResponseDelegateBP, FLootLockerOpenLootBoxResponse, Response);
/** Blueprint response delegate for deleting asset instance responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FDeleteAssetInstanceResponseDelegateBP, FLootLockerDeleteAssetInstanceResponse, Response);

//==================================================
// User Generated Content Delegates
//==================================================
/** Blueprint response delegate for creating asset candidate responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FCreateAssetCandidateResponseDelegateBP, FLootLockerCreateAssetCandidateResponse, Response);
/** Blueprint response delegate for asset candidate responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAssetCandidateResponseDelegateBP, FLootLockerAssetCandidateResponse, Response);
/** Blueprint response delegate for asset candidates responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FAssetCandidatesResponseDelegateBP, FLootLockerAssetCandidatesResponse, Response);

//==================================================
// Progression Delegates
//==================================================
/** Blueprint response delegate for progression responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerProgressionResponseBP, FLootLockerProgressionResponse, Response);
/** Blueprint response delegate for paginated progressions responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPaginatedProgressionsResponseBP, FLootLockerPaginatedProgressionsResponse, Response);
/** Blueprint response delegate for paginated progression tiers responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPaginatedProgressionTiersResponseBP, FLootLockerPaginatedProgressionTiersResponse, Response);

//==================================================
// Instance Progression Delegates
//==================================================
/** Blueprint response delegate for instance progression responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerInstanceProgressionResponseBP, FLootLockerInstanceProgressionResponse, Response);
/** Blueprint response delegate for paginated instance progressions responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPaginatedInstanceProgressionsResponseBP, FLootLockerPaginatedInstanceProgressionResponse, Response);
/** Blueprint response delegate for instance progression with rewards responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerInstanceProgressionWithRewardsResponseBP, FLootLockerInstanceProgressionWithRewardsResponse, Response);

//==================================================
// Map Delegates
//==================================================
/** Blueprint response delegate for getting maps responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FGetMapsResponseDelegateBP, FLootLockerGetMapsResponse, Response);

//==================================================
// Purchase Delegates
//==================================================
/** Blueprint response delegate for activating rental asset responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FActivateRentalAssetResponseDelegateBP, FLootLockerActivateRentalAssetResponse, Response);
/** Blueprint response delegate for beginning Steam purchase redemption responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerBeginSteamPurchaseRedemptionDelegateBP, FLootLockerBeginSteamPurchaseRedemptionResponse, Response);
/** Blueprint response delegate for querying Steam purchase redemption status responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerQuerySteamPurchaseRedemptionStatusDelegateBP, FLootLockerQuerySteamPurchaseRedemptionStatusResponse, Response);
/** Blueprint response delegate for refund by entitlement IDs responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerRefundByEntitlementIdsResponseDelegate, FLootLockerRefundByEntitlementIdsResponse, Response);
/** Blueprint response delegate for creating a Stripe Checkout session */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerCreateStripeCheckoutSessionDelegateBP, FLootLockerCreateStripeCheckoutSessionResponse, Response);
/** Blueprint response delegate for getting an Xbox service ticket */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerXboxServiceTicketResponseBP, FLootLockerXboxServiceTicketResponse, Response);
/** Blueprint response delegate for initiating an async purchase */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerAsyncPurchaseInitiatedDelegateBP, FLootLockerAsyncPurchaseInitiatedResponse, Response);
/** Blueprint response delegate for polling the status of an async purchase */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerAsyncPurchaseStatusDelegateBP, FLootLockerAsyncPurchaseStatusResponse, Response);

//==================================================
// Trigger Delegates
//==================================================
/** Blueprint response delegate for invoking triggers by key responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerInvokeTriggersByKeyResponseBP, FLootLockerInvokeTriggersByKeyResponse, Response);

//==================================================
// Notification Delegates
//==================================================
/** Blueprint response delegate for listing notifications responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListNotificationsResponseBP, FLootLockerListNotificationsResponse, Response);
/** Blueprint response delegate for reading notifications responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerReadNotificationsResponseBP, FLootLockerReadNotificationsResponse, Response);

//==================================================
// Broadcast Delegates
//==================================================
/** Blueprint response delegate for listing broadcasts responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListBroadcastsResponseBP, FLootLockerListBroadcastsResponse, Response);
/** Blueprint response delegate for internal listing broadcasts responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerInternalListBroadcastsResponseBP, FLootLockerInternalListBroadcastsResponse, Response);

//==================================================
// Message Delegates
//==================================================
/** Blueprint response delegate for messages responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FMessagesResponseDelegateBP, FLootLockerMessagesResponse, Response);

//==================================================
// Leaderboard Delegates
//==================================================
/** Blueprint response delegate for listing leaderboards responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListLeaderboardsResponseBP, FLootLockerListLeaderboardsResponse, Response);
/** Blueprint response delegate for getting member rank responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetMemberRankResponseBP, FLootLockerGetMemberRankResponse, Response);
/** Blueprint response delegate for getting leaderboard by list of members responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetByListOfMembersResponseBP, FLootLockerGetByListOfMembersResponse, Response);
/** Blueprint response delegate for getting score list responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetScoreListResponseBP, FLootLockerGetScoreListResponse, Response);
/** Blueprint response delegate for submitting score responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerSubmitScoreResponseBP, FLootLockerSubmitScoreResponse, Response);
/** Blueprint response delegate for getting all member ranks responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetAllMemberRanksResponseBP, FLootLockerGetAllMemberRanksResponse, Response);
/** Blueprint response delegate for leaderboard details responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerLeaderboardDetailsResponseBP, FLootLockerLeaderboardDetailsResponse, Response);
/** Blueprint response delegate for leaderboard archive responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerLeaderboardArchiveResponseBP, FLootLockerLeaderboardArchiveResponse, Response);
/** Blueprint response delegate for leaderboard archive detail responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerLeaderboardArchiveDetailResponseBP, FLootLockerLeaderboardArchiveDetailsResponse, Response);

//==================================================
// Drop Table Delegates
//==================================================
/** Blueprint response delegate for computing and locking drop table responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerComputeAndLockDropTableResponseBP, FLootLockerComputeAndLockDropTableResponse, Response);
/** Blueprint response delegate for picking drops from drop table responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FFLootLockerPickDropsFromDropTableResponseBP, FLootLockerPickDropsFromDropTableResponse, Response);

//==================================================
// Currency Delegates
//==================================================
/** Blueprint response delegate for listing currencies responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListCurrenciesResponseBP, FLootLockerListCurrenciesResponse, Response);
/** Blueprint response delegate for getting currency details responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetCurrencyDetailsResponseBP, FLootLockerGetCurrencyDetailsResponse, Response);
/** Blueprint response delegate for listing denominations responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListDenominationsResponseBP, FLootLockerListDenominationsResponse, Response);

//==================================================
// Platform Key Delegates
//==================================================
/** Blueprint response delegate for listing platform keys responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListPlatformKeysResponseBP, FLootLockerListPlatformKeysResponse, Response);

//==================================================
// Balance Delegates
//==================================================
/** Blueprint response delegate for listing balances for wallet responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListBalancesForWalletResponseBP, FLootLockerListBalancesForWalletResponse, Response);
/** Blueprint response delegate for getting wallet responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetWalletResponseBP, FLootLockerGetWalletResponse, Response);
/** Blueprint response delegate for crediting wallet responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerCreditWalletResponseBP, FLootLockerCreditWalletResponse, Response);
/** Blueprint response delegate for debiting wallet responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerDebitWalletResponseBP, FLootLockerDebitWalletResponse, Response);
/** Blueprint response delegate for creating wallet responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerCreateWalletResponseBP, FLootLockerCreateWalletResponse, Response);

//==================================================
// Catalog Delegates
//==================================================
/** Blueprint response delegate for listing catalogs responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListCatalogsResponseBP, FLootLockerListCatalogsResponse, Response);
/** Blueprint response delegate for listing catalog prices responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListCatalogPricesResponseBP, FLootLockerListCatalogPricesResponse, Response);
/** Blueprint response delegate for listing catalog prices responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListCatalogPricesV2ResponseBP, FLootLockerListCatalogPricesV2Response, Response);
/** Blueprint response delegate for listing catalog items by id responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListCatalogItemsByIdResponseBP, FLootLockerListCatalogItemsByIdResponse, Response);
/** Blueprint response delegate for internal listing catalog prices responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FInternalLootLockerListCatalogPricesResponseBP, FInternalLootLockerListCatalogPricesResponse, Response);
/** Blueprint response delegate for internal listing catalog prices responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FInternalLootLockerListCatalogPricesV2ResponseBP, FInternalLootLockerListCatalogPricesV2Response, Response);

//==================================================
// Entitlement Delegates
//==================================================
/** Blueprint response delegate for listing entitlements responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListEntitlementsResponseBP, FLootLockerEntitlementHistoryResponse, Response);
/** Blueprint response delegate for single entitlement responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerSingleEntitlementResponseBP, FLootLockerSingleEntitlementResponse, Response);

//==================================================
// Referral Delegates
//==================================================
/** Blueprint response delegate for referral invite responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerReferralInviteResponseBP, FLootLockerReferralInviteResponse, Response);
/** Blueprint response delegate for referral list responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerReferralListResponseBP, FLootLockerReferralListResponse, Response);

//==================================================
// Equipment Delegates
//==================================================
/** Blueprint response delegate for equipment loadout responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerEquipmentLoadoutResponseBP, FLootLockerEquipmentLoadoutResponse, Response);
/** Blueprint response delegate for equipment slot candidates responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerEquipmentSlotCandidatesResponseBP, FLootLockerEquipmentSlotCandidatesResponse, Response);
/** Blueprint response delegate for equip responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerEquipmentEquipResponseBP, FLootLockerEquipmentEquipResponse, Response);

//=============================================
// Identity Delegates
//=============================================
/** Blueprint response delegate for reading the current identity */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerIdentityResponseBP, FLootLockerIdentityResponse, Response);
/** Blueprint response delegate for looking identities up */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerIdentityLookupResponseBP, FLootLockerIdentityLookupResponse, Response);
/** Blueprint response delegate for linking a provider credential */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerIdentityLinkResponseBP, FLootLockerIdentityLinkResponse, Response);
/** Blueprint response delegate for previewing an identity merge */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerIdentityMergePreviewResponseBP, FLootLockerIdentityMergePreviewResponse, Response);
/** Blueprint response delegate for merging identities */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerIdentityMergeResponseBP, FLootLockerIdentityMergeResponse, Response);

//==================================================
// Feedback Delegates
//==================================================
/** Blueprint response delegate for listing feedback categories responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListFeedbackCategoryResponseBP, FLootLockerFeedbackCategoryResponse, Response);
/** Blueprint response delegate for sending feedback responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerSendFeedbackResponseBP, FLootLockerResponse, Response);

//==================================================
// Metadata Delegates
//==================================================
/** Blueprint response delegate for listing metadata responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListMetadataResponseBP, FLootLockerListMetadataResponse, Response);
/** Blueprint response delegate for getting metadata responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetMetadataResponseBP, FLootLockerGetMetadataResponse, Response);
/** Blueprint response delegate for getting multisource metadata responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetMultisourceMetadataResponseBP, FLootLockerGetMultisourceMetadataResponse, Response);
/** Blueprint response delegate for setting metadata responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerSetMetadataResponseBP, FLootLockerSetMetadataResponse, Response);

//==================================================
// Survey Delegates
//==================================================
/** Blueprint response delegate for listing surveys */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListSurveysResponseBP, FLootLockerListSurveysResponse, Response);
/** Blueprint response delegate for getting a single survey */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetSurveyResponseBP, FLootLockerGetSurveyResponse, Response);
/** Blueprint response delegate for completing a survey */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerCompleteSurveyResponseBP, FLootLockerCompleteSurveyResponse, Response);

//==================================================
// Follower Delegates
//==================================================
/** Blueprint response delegate for listing followers responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListFollowersResponseBP, FLootLockerListFollowersResponse, Response);
/** Blueprint response delegate for follow action responses */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerFollowActionResponseBP, FLootLockerFollowActionResponse, Response);

//==================================================
// Friend Delegates
//==================================================
/** Blueprint response delegate for listing friends */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListFriendsResponseBP, FLootLockerListFriendsResponse, Response);
/** Blueprint response delegate for listing incoming friend requests */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListIncomingFriendRequestsResponseBP, FLootLockerListIncomingFriendRequestsResponse, Response);
/** Blueprint response delegate for listing outgoing friend requests */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListOutgoingFriendRequestsResponseBP, FLootLockerListOutgoingFriendRequestsResponse, Response);
/** Blueprint response delegate for actions taken towards the friends list */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerFriendActionResponseBP, FLootLockerFriendActionResponse, Response);
/** Blueprint response delegate for listing blocked players */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerListBlockedPlayersResponseBP, FLootLockerListBlockedPlayersResponse, Response);
/** Blueprint response delegate for getting a friend */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerGetFriendResponseBP, FLootLockerGetFriendResponse, Response);

//==================================================
// Miscellaneous Delegates
//==================================================
/**
 Blueprint response delegate for fetching server time
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FTimeResponseDelegateBP, FLootLockerTimeResponse, Response);
/**
 Blueprint response delegate for fetching game info
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FGameInfoResponseDelegateBP, FLootLockerGameInfoResponse, Response);
/**
 Blueprint response delegate for CheckConnectionStatus
*/
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerConnectionStateResponseBP, FLootLockerConnectionStateResponse, Response);

//==================================================
// Publisher Account Delegates
//==================================================
/** Blueprint response delegate for a publisher-account signup */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPublisherAccountSignUpResponseDelegateBP, FLootLockerPublisherAccountSignUpResponse, Response);
/** Blueprint response delegate for a publisher session */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPublisherAccountSessionResponseDelegateBP, FLootLockerPublisherAccountSessionResponse, Response);
/** Blueprint response delegate for a publisher-account game session exchange */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPublisherAccountExchangeSessionResponseDelegateBP, FLootLockerPublisherAccountExchangeSessionResponse, Response);
/** Blueprint response delegate for listing a caller's publisher sessions */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPublisherAccountListSessionsResponseDelegateBP, FLootLockerPublisherAccountListSessionsResponse, Response);
/** Blueprint response delegate for completing a remote-login lease */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPublisherAccountCompleteLeaseResponseDelegateBP, FLootLockerPublisherAccountCompleteLeaseResponse, Response);

//==================================================
// Playtest Delegates
//==================================================
/** Blueprint response delegate for getting a playtest's onboarding status */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerPlaytestOnboardingStatusResponseBP, FLootLockerPlaytestOnboardingStatusResponse, Response);
/** Blueprint response delegate for completing playtest onboarding */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerCompletePlaytestOnboardingResponseBP, FLootLockerCompletePlaytestOnboardingResponse, Response);
/** Blueprint response delegate for acknowledging a playtest document */
DECLARE_DYNAMIC_DELEGATE_OneParam(FLootLockerAcknowledgePlaytestDocumentResponseBP, FLootLockerAcknowledgePlaytestDocumentResponse, Response);
// Submitting playtest answers reuses FLootLockerSetMetadataResponseBP, declared with the metadata delegates.

//==================================================
// Presence Delegates
//==================================================
/** Blueprint response delegate for basic presence operation responses */
DECLARE_DYNAMIC_DELEGATE_TwoParams(FLootLockerPresenceResponseBP, bool, bSuccess, FString, ErrorMessage);


UCLASS(Blueprintable)
class LOOTLOCKERSDK_API ULootLockerManager : public UObject
{
    GENERATED_BODY()

public:
    //==================================================
    // Player State
    //==================================================
    /**
     Get active player ULIDs since game start (or state initialization)

    @return Array of player ULIDs considered active since game start
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static TArray<FString> GetActivePlayerUlids();

    /**
     Mark a player's state as inactive

    @param PlayerUlid ULID of the player to set inactive
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static void SetPlayerUlidToInactive(const FString& PlayerUlid);

    /**
     Mark a player's state as active

    @param PlayerUlid ULID of the player to set active
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static void SetPlayerUlidToActive(const FString& PlayerUlid);

    /**
     Mark all currently active players as inactive
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static void SetAllPlayersToInactive();

    /**
     Mark all players inactive except the specified player

    @param PlayerUlid ULID of the player to keep active
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static void SetAllPlayersToInactiveExceptForPlayer(const FString& PlayerUlid);

    /**
     Get ULIDs that have a cached state

    @return Array of player ULIDs with cached state
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static TArray<FString> GetCachedPlayerUlids();

    /**
     Get the default player ULID used when no player is specified

    @return ULID of the default player used for unspecified requests
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static FString GetDefaultPlayerUlid();

    /**
     Set the default player state used when no player is specified

    @param PlayerUlid ULID of the player to set as default
    @return True if the operation succeeded; false otherwise
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static bool SetDefaultPlayer(const FString& PlayerUlid);

    /**
     Get saved state for a player ULID (or default if none supplied; empty if neither exist)

    @param PlayerUlid ULID of the player to retrieve state for (empty uses default)
    @return Player state for the specified ULID, or the default player, or an empty state if none exist
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static FLootLockerPlayerData GetSavedStateOrDefaultOrEmptyForPlayer(const FString& PlayerUlid);

    /**
     Clear cached state for the specified player (forces re-authentication)

    @param PlayerUlid ULID of the player whose cache to clear
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static void ClearCacheForPlayer(const FString& PlayerUlid);

    /**
     Clear cached state for all players except the specified one

    @param PlayerUlid ULID of the player whose cache to retain
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static void ClearAllPlayerCachesExceptForPlayer(const FString& PlayerUlid);

    /**
     Clear cached state for all players (forces re-authentication)
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player State")
    static void ClearAllPlayerCaches();

    //==================================================
    // Authentication
    //==================================================

    /**
     Add a player state manually from externally sourced data (e.g. after a server side token exchange) without performing an authentication call.
     Use when you already possess valid session / refresh tokens and player metadata and just want to prime the local cache.

     @param SessionToken Session token to use for authenticated requests for this player
     @param PlayerUlid Unique ULID identifying the player whose state is being cached
     @param CurrentPlatform Platform / authentication method this session represents
     @param RefreshToken Optional: Refresh token used to renew the session when it expires
     @param PlayerIdentifier Optional: Player identifier used when the session was created
     @param PlayerPublicUid Optional: Public UID of the player
     @param PlayerName Optional: Display name of the player
     @param WhiteLabelEmail Optional: White Label email (only when platform is White Label)
     @param WhiteLabelToken Optional: Token identifying the current White Label session
     @param LastSignIn Optional: Timestamp string of when the player last authenticated
     @param PlayerCreatedAt Optional: Timestamp string of when the player account was created
     @param SessionOptionals Optional: Additional session option values associated with the session
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = 3, RefreshToken = "", PlayerIdentifier = "", PlayerUlid = "", PlayerPublicUid = "", PlayerName = "", WhiteLabelEmail = "", WhiteLabelToken = "", LastSignIn = "", PlayerCreatedAt = "", AutoCreateRefTerm = "SessionOptionals"))
    static void StartSessionManual(const FString& SessionToken, const FString& PlayerUlid, FLootLockerPlatformRepresentation CurrentPlatform, const FString& RefreshToken, const FString& PlayerIdentifier, const FString& PlayerPublicUid, const FString& PlayerName, const FString& WhiteLabelEmail, const FString& WhiteLabelToken, const FString& LastSignIn, const FString& PlayerCreatedAt, const FLootLockerSessionOptionals& SessionOptionals);

    /**
     Start a session for a PlayStation Network user (Deprecated – use VerifyPlayerAndStartPlaystationNetworkSession).
     A game can support multiple platforms, but it is recommended that a build only supports one platform per build.

     @param PsnOnlineId PSN Online ID of the player
     @param OnStartedSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (DeprecatedFunction, DeprecationMessage="This method is deprecated, please use VerifyPlayerAndStartPlaystationNetworkSession instead.", AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals")) // Deprecation date 2025-09-24
    static UPARAM(DisplayName = "RequestId") FString StartPlaystationNetworkSession(const FString& PsnOnlineId, const FAuthResponseBP& OnStartedSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a PlayStation Network session using an authorization code (v1/v2 flow). For v3 tokens (prefixed with v3) use VerifyPlayerAndStartPlaystationNetworkV3Session.
     A game can support multiple platforms, but each build should typically target only one.

     @param AuthCode Authorization code received from PSN after successful login
     @param AccountID Numeric account identifier returned by PSN
     @param OnCompletedRequest Delegate for handling the server response
     @param PsnIssuerId Optional: PSN issuer id to use (defaults to 256 = production) when verifying the player
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "PsnIssuerId,Optionals", PsnIssuerId = 256, AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString VerifyPlayerAndStartPlaystationNetworkSession(const FString& AuthCode, const FString& AccountID, const FAuthResponseBP& OnCompletedRequest, int PsnIssuerId, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a PlayStation Network session using the v3 authentication flow (tokens starting with v3 indicate this flow).
     A game can support multiple platforms, but each build should typically target only one.

     @param AuthCode Authorization code received from PSN (v3 flow)
     @param EnvIssuerId Optional: Environment issuer id to use (defaults to 256 = production)
     @param OnCompletedRequest Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "EnvIssuerId,Optionals", EnvIssuerId = 256, AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString VerifyPlayerAndStartPlaystationNetworkV3Session(const FString& AuthCode, const FAuthResponseBP& OnCompletedRequest, int EnvIssuerId, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for an Android user.
     A game can support multiple platforms, but each build should typically target only one.

     @param DeviceId Device identifier for the player (e.g. generated unique device id)
     @param OnStartedSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartAndroidSession(const FString& DeviceId, const FAuthResponseBP& OnStartedSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for an Amazon Luna user.
     A game can support multiple platforms, but each build should typically target only one.

     @param AmazonLunaGuid Amazon Luna GUID identifying the player
     @param OnStartedSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartAmazonLunaSession(const FString& AmazonLunaGuid, const FAuthResponseBP& OnStartedSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for a Steam user using a session ticket.
     Optionally specify a Steam App ID if multiple are configured for your game in the LootLocker console.
     A game can support multiple platforms, but each build should typically target only one.

     @param SteamSessionTicket Platform-specific Steam session ticket
     @param SteamAppId Optional: Specific Steam App ID to verify against (blank = default)
     @param OnCompletedRequest Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "SteamAppId,Optionals", SteamAppId = "", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartSteamSessionUsingTicket(const FString& SteamSessionTicket, const FString& SteamAppId, const FAuthResponseBP& OnCompletedRequest, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for a Nintendo Switch user.
     The Nintendo Switch platform must be enabled for your game in the LootLocker web console.

     @param NSAIdToken Nintendo Switch Account (NSA) id token
     @param OnStartedNintendoSwitchSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartNintendoSwitchSession(const FString& NSAIdToken, const FAuthResponseBP& OnStartedNintendoSwitchSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for an Xbox user.
     The Xbox platform must be enabled for your game in the LootLocker web console.

     @param XboxUserToken Xbox user token
     @param OnStartedXboxSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartXboxSession(const FString& XboxUserToken, const FAuthResponseBP& OnStartedXboxSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session using Sign in with Apple.
     The Apple sign-in platform must be enabled for your game in the LootLocker web console.

     @param AuthorizationCode Authorization code provided by Apple
     @param OnStartedAppleSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartAppleSession(const FString& AuthorizationCode, const FAppleSessionResponseBP& OnStartedAppleSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Refresh an existing Sign in with Apple session.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new login is required.
     The Apple sign-in platform must be enabled for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartAppleSession (resolved from stored data if empty)
     @param OnRefreshAppleSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid,Optionals", ForPlayerWithUlid="", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString RefreshAppleSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FAppleSessionResponseBP& OnRefreshAppleSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session using Apple Game Center identity verification.
     The Apple platform must be enabled for your game.

     @param BundleId Apple Game Center bundle id of your app
     @param PlayerId Apple Game Center player id
     @param PublicKeyUrl Public key URL from Apple Game Center Identity Verification
     @param Signature Signature from Apple Game Center Identity Verification
     @param Salt Salt value from Apple Game Center Identity Verification
     @param Timestamp Timestamp from Apple Game Center Identity Verification
     @param OnStartedAppleGameCenterSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartAppleGameCenterSession(const FString& BundleId, const FString& PlayerId, const FString& PublicKeyUrl, const FString& Signature, const FString& Salt, const FString& Timestamp, const FLootLockerAppleGameCenterSessionResponseBP& OnStartedAppleGameCenterSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Refresh an existing Apple Game Center session.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new login is required.
     The Apple platform must be enabled for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartAppleGameCenterSession (resolved from stored data if empty)
     @param OnRefreshAppleGameCenterSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid,Optionals", ForPlayerWithUlid="", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString RefreshAppleGameCenterSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FLootLockerAppleGameCenterSessionResponseBP& OnRefreshAppleGameCenterSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for a Google user (default platform).
     The Google sign-in platform must be enabled for your game.

     @param IdToken Google ID token for the player
     @param OnStartedGoogleSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartGoogleSession(const FString& IdToken, const FGoogleSessionResponseBP& OnStartedGoogleSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for a Google user targeting a specific Google OAuth2 Client ID platform.
     The desired Google platform must be enabled for your game.

     @param IdToken Google ID token for the player
     @param Platform Google OAuth2 client platform enum value
     @param OnStartedGoogleSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartGoogleSessionForPlatform(const FString& IdToken, ELootLockerGoogleClientPlatform Platform, const FGoogleSessionResponseBP& OnStartedGoogleSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Refresh an existing Google session.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new login is required.
     The Google platform must be enabled for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartGoogleSession (resolved from stored data if empty)
     @param OnRefreshGoogleSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid,Optionals", ForPlayerWithUlid="", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString RefreshGoogleSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FGoogleSessionResponseBP& OnRefreshGoogleSessionCompleted, const FLootLockerSessionOptionals& Optionals);
    
    /**
     Start a LootLocker session for a Google Play Games user.
     The Google Play Games platform must be enabled for your game.

     @param AuthCode Authorization code from Google Play Games Sign-In
     @param OnStartedGooglePlayGamesSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartGooglePlayGamesSession(const FString& AuthCode, const FGooglePlayGamesSessionResponseBP& OnStartedGooglePlayGamesSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Refresh an existing Google Play Games session.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new login is required.
     The Google Play Games platform must be enabled for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartGooglePlayGamesSession (resolved from stored data if empty)
     @param OnRefreshGooglePlayGamesSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid,Optionals", ForPlayerWithUlid="", RefreshToken="", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString RefreshGooglePlayGamesSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FGooglePlayGamesSessionResponseBP& OnRefreshGooglePlayGamesSessionCompleted, const FLootLockerSessionOptionals& Optionals);
    
    /**
     Start a LootLocker session for an Epic Online Services (EOS) user.
     The Epic Games platform must be enabled for your game.

     @param IdToken EOS id token for the player
     @param OnStartedEpicSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartEpicSession(const FString& IdToken, const FEpicSessionResponseBP& OnStartedEpicSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Refresh an existing Epic session.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new login is required.
     The Epic Games platform must be enabled for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartEpicSession (resolved from stored data if empty)
     @param OnRefreshEpicSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid,Optionals", ForPlayerWithUlid="", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString RefreshEpicSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FEpicSessionResponseBP& OnRefreshEpicSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Start a LootLocker session for a Meta / Oculus user.
     The Meta platform must be enabled for your game.

     @param UserId User id received from Oculus
     @param Nonce Nonce received from Oculus
     @param OnMetaSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartMetaSession(const FString& UserId, const FString& Nonce, const FLootLockerMetaSessionResponseBP& OnMetaSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Refresh an existing Meta / Oculus session.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new login is required.
     The Meta platform must be enabled for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartMetaSession (resolved from stored data if empty)
     @param OnRefreshMetaSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid,Optionals", ForPlayerWithUlid="", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString RefreshMetaSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FLootLockerMetaSessionResponseBP& OnRefreshMetaSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Create a new user using the White Label login system.
     The White Label platform must be enabled for your game.

     @param Email Email for the new user
     @param Password Password for the new user
     @param OnWhiteLabelAccountCreationRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelCreateAccount(const FString& Email, const FString& Password, const FLootLockerLoginResponseDelegateBP& OnWhiteLabelAccountCreationRequestCompleted);

    /**
     Create a new White Label user account including answers to custom sign-up fields.

     Call @ref GetWhiteLabelSignUpFields first to retrieve the fields configured for this game,
     then pass the player's answers.

     @param Email Email for the new user
     @param Password Password for the new user
     @param CustomFields Answers to custom sign-up fields configured in the web console
     @param OnWhiteLabelAccountCreationRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelCreateAccountWithCustomFields(const FString& Email, const FString& Password, const TArray<FLootLockerWhiteLabelCustomSignUpFieldValue>& CustomFields, const FLootLockerLoginResponseDelegateBP& OnWhiteLabelAccountCreationRequestCompleted);

    /**
     Retrieve the list of custom sign-up fields configured for this game.

     Use the returned fields to build a sign-up form, then pass the player's answers
     to @ref WhiteLabelCreateAccountWithCustomFields.

     @param OnGetWhiteLabelSignUpFieldsRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString GetWhiteLabelSignUpFields(const FLootLockerSignUpFieldsResponseDelegateBP& OnGetWhiteLabelSignUpFieldsRequestCompleted);

    /**
     Log in a White Label user (email + password) and verify credentials without starting a LootLocker session.
     Prefer WhiteLabelLoginAndStartSession unless you intentionally need a separated flow.
     Set Remember=true to prolong session lifetime.

     @param Email Email for the White Label account
     @param Password Password for the White Label account
     @param OnWhiteLabelLoginRequestCompleted Delegate for handling the server response
     @param Remember Optional: Whether to prolong the session lifetime
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = 3))
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelLogin(const FString& Email, const FString& Password, const FLootLockerLoginResponseDelegateBP& OnWhiteLabelLoginRequestCompleted, const bool Remember = false);

    /**
     Start a LootLocker session using cached White Label credentials (token + email) if present.
     Prefer WhiteLabelLoginAndStartSession unless you intentionally need a separated flow.

     @param OnStartWhiteLabelSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelStartSession(const FAuthResponseBP& OnStartWhiteLabelSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Log in and start a LootLocker session in a single step using a White Label account.
     Use this as the primary White Label authentication flow.

     @param Email Email for the White Label account
     @param Password Password for the White Label account
     @param OnWhiteLabelLoginAndStartSessionRequestCompleted Delegate for handling the server response
     @param Remember Optional: Whether to prolong the session lifetime
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelLoginAndStartSession(const FString& Email, const FString& Password, const FLootLockerWhiteLabelLoginAndSessionResponseDelegateBP& OnWhiteLabelLoginAndStartSessionRequestCompleted, const bool Remember, const FLootLockerSessionOptionals& Optionals);

    /**
     Verify that a cached White Label session token (for the stored email) is still valid.
     Use the response to decide whether to start a session with WhiteLabelStartSession or prompt for login.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnVerifyWhiteLabelSessionRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelVerifySession(const FString& ForPlayerWithUlid, const FLootLockerVerifySessionResponseBP& OnVerifyWhiteLabelSessionRequestCompleted);

    /**
     Request that a verification email is sent to the specified White Label user id.
     White Label and account verification must both be enabled for your game.

     @param UserId User id for the White Label user
     @param OnRequestWhiteLabelUserVerificationRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelRequestUserVerification(const int& UserId, const FLootLockerDefaultResponseBP& OnRequestWhiteLabelUserVerificationRequestCompleted);

    /**
     Request that a verification email is sent to the White Label user with the specified email.
     White Label and account verification must both be enabled for your game.

     @param Email Email of the White Label user
     @param OnRequestWhiteLabelUserVerificationRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelRequestUserVerificationByEmail(const FString& Email, const FLootLockerDefaultResponseBP& OnRequestWhiteLabelUserVerificationRequestCompleted);

    /**
     Request a password reset email for the specified White Label user email.
     The White Label platform must be enabled for your game.

     @param Email Email of the White Label user
     @param OnResetWhiteLabelPasswordRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString WhiteLabelResetPassword(const FString& Email, const FLootLockerDefaultResponseBP& OnResetWhiteLabelPasswordRequestCompleted);

    /**
     Start a guest session. Optionally provide a custom unique PlayerIdentifier (otherwise one will be generated).

     @param OnCompletedRequestBP Delegate for handling the server response
     @param PlayerIdentifier Optional: Custom unique identifier to associate with this guest player (auto-generated if empty)
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals,RequestId", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString GuestLogin(const FAuthResponseBP& OnCompletedRequestBP, const FString& PlayerIdentifier, const FLootLockerSessionOptionals& Optionals);
    
    /**
     Start a LootLocker session for a Discord user.
     The Discord sign-in platform must be enabled for your game.

     @param AccessToken Access token from Discord OAuth
     @param OnStartedDiscordSessionRequestCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "Optionals", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString StartDiscordSession(const FString& AccessToken, const FDiscordSessionResponseBP& OnStartedDiscordSessionRequestCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Refresh an existing Discord session.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new login is required.
     The Discord platform must be enabled for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartDiscordSession (resolved from stored data if empty)
     @param OnRefreshDiscordSessionCompleted Delegate for handling the server response
     @param Optionals Optional: Additional session options applied when starting the session
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid,Optionals", ForPlayerWithUlid="", RefreshToken="", AutoCreateRefTerm = "Optionals"))
    static UPARAM(DisplayName = "RequestId") FString RefreshDiscordSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FDiscordSessionResponseBP& OnRefreshDiscordSessionCompleted, const FLootLockerSessionOptionals& Optionals);

    /**
     Verify the player's identity with the selected platform (Deprecated – use VerifyPlayerAndStartPlaystationNetworkSession or VerifyPlayerAndStartSteamSession).
     Required only if using the legacy separate verification + start session flow.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param PlatformToken Platform-specific authentication token
     @param OnVerifyPlayerRequestCompleted Delegate for handling the server response
     @param Platform Optional: Explicit platform name to verify against (auto-detected if empty)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication", meta = (DeprecatedFunction, DeprecationMessage="This method is deprecated, please use VerifyPlayerAndStartPlaystationNetworkSession or VerifyPlayerAndStartSteamSession instead.")) // Deprecation date 2025-09-24
    static UPARAM(DisplayName = "RequestId") FString VerifyPlayer(const FString& ForPlayerWithUlid, const FString& PlatformToken, const FLootLockerDefaultResponseBP& OnVerifyPlayerRequestCompleted, FString Platform = FString(TEXT("")));

    /**
     End the active session for a player (no-op if no active session).
     Terminates the server-side session; further requests with its token will receive 401 Unauthorized.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnEndSessionRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString EndSession(const FString& ForPlayerWithUlid, const FLootLockerDefaultResponseBP& OnEndSessionRequestCompleted);

    /**
     Get the ban status for a player.

     Use this after a session start fails with error code `player_banned` to retrieve the ban
     reason and duration so the game client can surface it to the player.
     This endpoint authenticates with a game API key and does not require an active player session.

     @param PlayerUlid The ULID of the player to query
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Authentication")
    static UPARAM(DisplayName = "RequestId") FString GetPlayerBanStatus(const FString& PlayerUlid, const FLootLockerBanStatusResponseBP& OnCompletedRequest);

    //==================================================
    // Connected Accounts
    //==================================================

    /**
     List identity providers (Apple, Google, etc.) connected to the current player's LootLocker account.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListConnectedAccounts(const FString& ForPlayerWithUlid, const FLootLockerListConnectedAccountsResponseBP& OnCompleteBP);

    /**
     Disconnect a linked identity provider account so it can no longer start sessions for this LootLocker player.
     Use to revoke a previously connected provider (Google, Apple, etc.).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AccountToDisconnect Identity provider to disconnect
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DisconnectAccount(const FString& ForPlayerWithUlid, const ELootLockerAccountProvider AccountToDisconnect, const FLootLockerDefaultResponseBP& OnCompleteBP);

    /**
     Connect a Google account to this LootLocker player, allowing future Google authentications to start sessions.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param IdToken Google ID token from sign-in
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectGoogleAccount(const FString& ForPlayerWithUlid, const FString& IdToken, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect a Google account (for a specific OAuth2 Client Platform) to this LootLocker player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param IdToken Google ID token from sign-in
     @param Platform Google OAuth2 client platform
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectGoogleAccountWithPlatform(const FString& ForPlayerWithUlid, const FString& IdToken, EGoogleAccountProviderPlatform Platform, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect an Apple account (authorized via REST Sign In) to this LootLocker player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AuthorizationCode Authorization code provided by Apple during sign-in
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectAppleAccountByRestSignIn(const FString& ForPlayerWithUlid, const FString& AuthorizationCode, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect a Twitch account to this LootLocker player enabling Twitch-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid, or the account may link to the wrong player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AuthorizationCode Authorization code provided by Twitch during sign-in
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectTwitchAccount(const FString& ForPlayerWithUlid, const FString& AuthorizationCode, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect a Steam account to this LootLocker player enabling Steam-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param SteamTicket The Steam session ticket (hex-encoded)
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectSteamAccount(const FString& ForPlayerWithUlid, const FString& SteamTicket, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect an Xbox account to this LootLocker player enabling Xbox-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param XboxUserToken The Xbox user token
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectXboxAccount(const FString& ForPlayerWithUlid, const FString& XboxUserToken, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect a Nintendo Switch account to this LootLocker player enabling Nintendo Switch-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param NSAIdToken The NSA ID token from Nintendo Switch sign in
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectNintendoAccount(const FString& ForPlayerWithUlid, const FString& NSAIdToken, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect a Google Play Games account to this LootLocker player enabling Google Play Games-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AuthCode The auth code from Google Play Games sign in
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectGooglePlayGamesAccount(const FString& ForPlayerWithUlid, const FString& AuthCode, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect an Epic account to this LootLocker player enabling Epic-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Token Token provided by Epic during sign-in
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectEpicAccount(const FString& ForPlayerWithUlid, const FString& Token, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect a PlayStation account to this LootLocker player enabling PlayStation-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Environment PlayStation environment (e.g. prod, dev, qa)
     @param Code Authorization / linkage code returned by PlayStation flow
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectPlaystationAccount(const FString& ForPlayerWithUlid, const FString& Environment, const FString& Code, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect a Discord account to this LootLocker player enabling Discord-based session starts.
     IMPORTANT: When using multiple players ensure you supply the correct ForPlayerWithUlid.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Token Token provided by Discord during sign-in
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectDiscordAccount(const FString& ForPlayerWithUlid, const FString& Token, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Connect an account authenticated via a remote session lease to this LootLocker player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Code Lease code returned when starting the remote session leasing process
     @param Nonce Nonce returned when starting the remote session leasing process
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ConnectRemoteSessionAccount(const FString& ForPlayerWithUlid, const FString& Code, const FString& Nonce, const FLootLockerAccountConnectedResponseBP& OnCompleteBP);

    /**
     Transfer one or more identity provider connections from one authenticated player to another.
     All requested providers must be transferable or the whole operation fails (no partial transfer).
     IMPORTANT: This is destructive for the source player; transferred providers will no longer authenticate that player.
     Limitations: Source must own the providers; destination must not already have them; providers must be active in game settings.

     NOTE: Requires ELootLockerMultiUserSessionMode::Hotseat to be configured (ULootLockerConfig::MultiUserSessionMode),
     because this method needs two simultaneously active local sessions. It returns an error if the current mode is
     SingleSession or ProfileSwitching.

     @param FromPlayerWithUlid ULID of the authenticated source player (providers moved FROM)
     @param ToPlayerWithUlid ULID of the authenticated destination player (providers moved TO)
     @param ProvidersToTransfer List of identity providers to transfer
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Connected Accounts")
    static UPARAM(DisplayName = "RequestId") FString TransferIdentityProvidersBetweenAccounts(const FString& FromPlayerWithUlid, const FString& ToPlayerWithUlid, TArray<ELootLockerAccountProvider> ProvidersToTransfer, const FLootLockerListConnectedAccountsResponseBP& OnCompleteBP);

    //==================================================
    // Remote Sessions
    //==================================================

    /**
     Start a remote session (Deprecated – use AsyncStartRemoteSession or AsyncStartRemoteSessionForLinking).
     Provides lease information for a secondary device and polls its status until completion or timeout.

     @param RemoteSessionLeaseInformation Delegate invoked once with lease info for the secondary device
     @param RemoteSessionLeaseStatusUpdate Delegate invoked periodically with updated lease status
     @param OnComplete Delegate invoked when the process completes (success or failure)
     @param PollingIntervalSeconds Optional: Seconds between status polls (default 1.0)
     @param TimeOutAfterMinutes Optional: Total minutes before timing out the process (default 5.0)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Remote Session", meta = (AdvancedDisplay = "PollingIntervalSeconds,TimeOutAfterMinutes", PollingIntervalSeconds = 1.0f, TimeOutAfterMinutes = 5.0f, DeprecatedFunction, DeprecationMessage = "This method is deprecated in favor of either method AsyncStartRemoteSession or AsyncStartRemoteSessionForLinking depending on your use case")) // Deprecation date 20250327
    static UPARAM(DisplayName = "RequestId") FString StartRemoteSession(const FLootLockerLeaseRemoteSessionResponseDelegateBP& RemoteSessionLeaseInformation, const FLootLockerRemoteSessionStatusPollingResponseDelegateBP& RemoteSessionLeaseStatusUpdate, const FLootLockerStartRemoteSessionResponseDelegateBP& OnComplete, float PollingIntervalSeconds, float TimeOutAfterMinutes);

    /**
     Start a remote session lease process with the intent to link an account to an existing player.
     Provides lease information for a secondary device and polls its status until completion or timeout.

     @param ForPlayerWithUlid The ULID of the player to link the remote account into
     @param RemoteSessionLeaseInformation Delegate invoked once with lease info for the secondary device
     @param RemoteSessionLeaseStatusUpdate Delegate invoked periodically with updated lease status
     @param OnComplete Delegate invoked when the process completes (success or failure)
     @param PollingIntervalSeconds Optional: Seconds between status polls (default 1.0)
     @param TimeOutAfterMinutes Optional: Total minutes before timing out the process (default 5.0)
     @param Provider Optional: Preloads the connection flow with which account provider to use for linking, so the user does not have to select it manually. Leave as Guest to let the user choose.
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Remote Session", meta = (AdvancedDisplay = "PollingIntervalSeconds,TimeOutAfterMinutes,Provider", PollingIntervalSeconds = 1.0f, TimeOutAfterMinutes = 5.0f))
    static UPARAM(DisplayName = "RequestId") FString StartRemoteSessionForLinking(const FString& ForPlayerWithUlid, const FLootLockerLeaseRemoteSessionResponseDelegateBP& RemoteSessionLeaseInformation, const FLootLockerRemoteSessionStatusPollingResponseDelegateBP& RemoteSessionLeaseStatusUpdate, const FLootLockerStartRemoteSessionResponseDelegateBP& OnComplete, float PollingIntervalSeconds, float TimeOutAfterMinutes, ELootLockerAccountProvider Provider = ELootLockerAccountProvider::Guest);

    /**
     Cancel an ongoing remote session process.

     @param ProcessID Identifier of the remote session process to cancel
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Remote Session")
    static void CancelRemoteSessionProcess(FString ProcessID);

    /**
     Refresh a session originally established through a remote session flow.
     HTTP 401 (Unauthorized) indicates the refresh token expired and a new remote session flow is required.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param RefreshToken Optional: Refresh token from StartRemoteSession (resolved from stored data if empty)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Remote Session", meta = (AdvancedDisplay = "RefreshToken,ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RefreshRemoteSession(const FString& ForPlayerWithUlid, const FString& RefreshToken, const FLootLockerRefreshRemoteSessionResponseDelegateBP& OnCompletedRequest);

    //==================================================
    //Players
    //==================================================

    /**
     Get profile information for the current player (ids, name and related identifiers) used in subsequent calls.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCurrentPlayerInfo(const FString& ForPlayerWithUlid, const FLootLockerGetCurrentPlayerInfoResponseBP& OnCompletedRequest);

    /**
     Retrieve profile information for multiple players using ULIDs, legacy ids, and/or public UIDs.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param PlayerIdsToLookUp Array of player ULIDs to look up
     @param PlayerLegacyIdsToLookUp Array of legacy integer player ids to look up
     @param PlayerPublicUidsToLookUp Array of public player UIDs to look up
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListPlayerInfo(const FString& ForPlayerWithUlid, TArray<FString> PlayerIdsToLookUp, TArray<int> PlayerLegacyIdsToLookUp, TArray<FString> PlayerPublicUidsToLookUp, const FLootLockerListPlayerInfoResponseBP& OnCompletedRequest);

    /**
     Get the full list of inventory asset instances owned by a player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetInventoryRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetInventory(const FString& ForPlayerWithUlid, const FPInventoryResponseBP& OnGetInventoryRequestCompleted);

    /**
     Get a paginated segment of the player's inventory starting after a given asset instance id.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param StartIndex Pagination pointer; returns items after this asset instance id
     @param OnGetInventoryRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetFullInventory(const FString ForPlayerWithUlid, int32 StartIndex, const FPInventoryResponseBP& OnGetInventoryRequestCompleted);

    /**
     Get a simplified list of the player's inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Request object containing filters and optional includes.
     @param PerPage Number of items to return per page
     @param Page Page number to retrieve
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid,Request,PerPage,Page", ForPlayerWithUlid="", PerPage="100", Page="1", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString ListPlayerInventory(const FString& ForPlayerWithUlid, const FLootLockerListSimplifiedInventoryRequest& Request, int PerPage, int Page, const FLootLockerSimpleInventoryResponseBP& OnCompletedRequest);

    /**
     List all item templates available in the game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param PerPage Number of item templates to return per page
     @param Page Page number to retrieve
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid,PerPage,Page", ForPlayerWithUlid="", PerPage="25", Page="1"))
    static UPARAM(DisplayName = "RequestId") FString ListItemTemplates(const FString& ForPlayerWithUlid, int PerPage, int Page, const FLootLockerListItemTemplatesResponseBP& OnCompletedRequest);

    /**
     List all items owned by the player, with optional filtering.

     These items come from item templates, not the legacy asset/asset-instance player inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param PerPage Number of items to return per page
     @param Page Page number to retrieve
     @param Name Optional prefix filter on the item template name
     @param ItemType Optional filter on item type (None, Instanced, Stackable)
     @param ConsumableFilter Optional filter on whether the item is consumable (All, Consumable, Not_consumable)
     @param Sort Optional field to sort by (None, Created_at, Updated_at, Source)
     @param Order Optional sort order (None, Asc, Desc)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid,PerPage,Page,Name,ItemType,ConsumableFilter,Sort,Order", ForPlayerWithUlid="", PerPage="25", Page="1"))
    static UPARAM(DisplayName = "RequestId") FString ListPlayerInventoryItems(const FString& ForPlayerWithUlid, int PerPage, int Page, const FString& Name, ELootLockerItemType ItemType, ELootLockerItemConsumableFilter ConsumableFilter, ELootLockerItemSortField Sort, ELootLockerItemSortOrder Order, const FLootLockerListPlayerInventoryItemsResponseBP& OnCompletedRequest);

    /**
     Get a single item owned by the player.

     These items come from item templates, not the legacy asset/asset-instance player inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param InventoryId The ULID of the inventory item to fetch
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetPlayerInventoryItem(const FString& ForPlayerWithUlid, const FString& InventoryId, const FLootLockerGetPlayerInventoryItemResponseBP& OnCompletedRequest);

    /**
     Delete a single item owned by the player.

     These items come from item templates, not the legacy asset/asset-instance player inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param InventoryId The ULID of the inventory item to delete
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeletePlayerInventoryItem(const FString& ForPlayerWithUlid, const FString& InventoryId, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
     Consume one or more of an item owned by the player.

     These items come from item templates, not the legacy asset/asset-instance player inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param InventoryId The ULID of the inventory item to consume
     @param Request Request object containing the number of items to consume
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid,Request", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString ConsumePlayerInventoryItem(const FString& ForPlayerWithUlid, const FString& InventoryId, const FLootLockerConsumeInventoryItemRequest& Request, const FLootLockerConsumePlayerInventoryItemResponseBP& OnCompletedRequest);

    /**
     Split a stackable item into a separate stack.

     These items come from item templates, not the legacy asset/asset-instance player inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param InventoryId The ULID of the item stack to split
     @param Request Request object containing the number of items to move to the new stack
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid,Request", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString SplitPlayerInventoryItemStack(const FString& ForPlayerWithUlid, const FString& InventoryId, const FLootLockerSplitInventoryItemStackRequest& Request, const FLootLockerSplitInventoryItemStackResponseBP& OnCompletedRequest);

    /**
     Merge two item stacks into one.

     These items come from item templates, not the legacy asset/asset-instance player inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Request object containing the source and target inventory ids
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid,Request", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString MergePlayerInventoryItemStacks(const FString& ForPlayerWithUlid, const FLootLockerMergeInventoryItemStacksRequest& Request, const FLootLockerMergeInventoryItemStacksResponseBP& OnCompletedRequest);

    /**
     Get a simplified list of the character's inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Identifier of the character whose inventory is being requested
     @param Request Request object containing filters and optional includes.
     @param PerPage Number of items to return per page
     @param Page Page number to retrieve
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid,Request,PerPage,Page", ForPlayerWithUlid="", PerPage="100", Page="1", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString ListCharacterInventory(const FString& ForPlayerWithUlid, int CharacterId, const FLootLockerListSimplifiedInventoryRequest& Request, int PerPage, int Page, const FLootLockerSimpleInventoryResponseBP& OnCompletedRequest);

    /**
     Get purchase data for a specific inventory item if it exists
     
     @param Item Inventory item to retrieve purchase data for
     @param OutPurchaseData Output parameter to receive the purchase data if available
     @return True if purchase data was successfully retrieved, false otherwise (e.g. if the item was not purchased or an error occurred)
     */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Players")
    static bool GetPurchaseDataForInventoryItem(const FLootLockerSimpleInventoryItem& Item, FLootLockerInventoryItemPurchaseData& OutPurchaseData);

    /**
     Get recently granted player assets since the last activation notification check.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCheckPlayerAssetDeactivationNotificationRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CheckPlayerAssetActivationNotification(const FString& ForPlayerWithUlid, const FPAssetNotificationResponseBP& OnCheckPlayerAssetDeactivationNotificationRequestCompleted);

    /**
     Get the current credit / currency balance of a player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetCurrencyBalance Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCurrencyBalance(const FString& ForPlayerWithUlid, const FPBalanceResponseBP& OnGetCurrencyBalance);

    /**
     Initiate DLC migration for the player (results appear later via asset notifications; poll after ~5 minutes).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnInitiateDlcMigration Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString InitiateDLCMigration(const FString& ForPlayerWithUlid, const FResponseCallbackBP& OnInitiateDlcMigration);

    /**
     List DLC identifiers migrated for the player (identifiers are returned as strings regardless of underlying numeric nature).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGotDlcMigration Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetDLCsMigration(const FString& ForPlayerWithUlid, const FPDlcResponseBP& OnGotDlcMigration);

    /**
     Reconcile the player's platform-owned DLCs and return the DLCs they currently hold.

     Ownership is verified server-side against the player's linked platform account (Meta or Steam), so the client cannot grant itself DLCs. Missing DLCs are granted and DLCs the player no longer owns are revoked.

     Reconciliation is serialized per player. If another reconciliation for the same player is already in flight this call does not reconcile and returns the player's current DLC list as-is, which may be slightly stale. Call it again shortly afterwards for an up-to-date list.

     Only Meta or Steam accounts support DLC checks. If the player has no linked account for the session's platform, or the platform is not supported, the request fails with a 400 status code.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCheckedDLCs Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CheckDLCs(const FString& ForPlayerWithUlid, const FPCheckDLCsResponseBP& OnCheckedDLCs);

    /**
     Set the player's profile visibility to private (inventory not shown publicly on external platforms).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnProfileSetPrivate Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SetProfilePrivate(const FString& ForPlayerWithUlid, const FResponseCallbackBP& OnProfileSetPrivate);

    /**
     Set the player's profile visibility to public (inventory may be shown on external platforms).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnProfileSetPublic Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SetProfilePublic(const FString& ForPlayerWithUlid, const FResponseCallbackBP& OnProfileSetPublic);

    /**
     Set (or change) the player's display name.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Name New display name to set
     @param OnSetPlayerName Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SetPlayerName(const FString& ForPlayerWithUlid, FString Name, const FPNameResponseBP& OnSetPlayerName);

    /**
     Get the player's current display name.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetPlayerName Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetPlayerName(const FString& ForPlayerWithUlid, const FPNameResponseBP& OnGetPlayerName);

    /**
     Look up player names on their last active platform (Deprecated – use LookupMultiplePlayersDataUsingIDs).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Request payload containing platforms and ids for lookup
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid="", DeprecatedFunction, DeprecationMessage = "This method is deprecated in favor of method LookupMultiplePlayersDataUsingIDs")) // Deprecation date 20250304
    static UPARAM(DisplayName = "RequestId") FString LookupMultiplePlayerNamesUsingIDs(const FString& ForPlayerWithUlid, const FLootLockerMultiplePlayerNamesRequest &Request, const FPMultiplePlayerNamesBP& OnCompletedRequest);
    
    /**
     Look up multiple players' data using a mix of supported identifier types.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Request payload containing platforms and ids for player data lookup
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString LookupMultiplePlayersDataUsingIDs(const FString& ForPlayerWithUlid, const FLootLockerLookupMultiplePlayersDataRequest& Request, const FPMultiplePlayerNamesBP& OnCompletedRequest);

    /**
     Look up player names using first-platform player ids and/or public UIDs.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Request payload with player ids and/or public UIDs
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString LookupMultiplePlayerNames1stPlatformIDs(const FString& ForPlayerWithUlid, const FLootLockerMultiplePlayerNamesAndPlatformsRequest& Request, const FPMultiplePlayersPlatformIdsBP& OnCompletedRequest);

    /**
     Mark the player for deletion (permanently removed after a 30 day grace period).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Players", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeletePlayer(const FString& ForPlayerWithUlid, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    //==================================================
    //Files
    //==================================================

    /**
     Upload a file owned by the player.
     Use for initial creation; subsequent updates use UpdateFile.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request File upload request payload
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UploadFile(const FString& ForPlayerWithUlid, const FLootLockerFileUploadRequest& Request, const FLootLockerUploadFileBP& OnComplete);

    /**
     Update an existing player-owned file with new content or metadata.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param FileId File id (retrieved from upload response or ListFiles)
     @param Request File update request payload
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UpdateFile(const FString& ForPlayerWithUlid, const int32 FileId, const FLootLockerFileUpdateRequest& Request, const FLootLockerUploadFileBP& OnComplete);

    /**
     List all files owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFiles(const FString& ForPlayerWithUlid, const FLootLockerFileListBP& OnComplete);

    /**
     List all public files owned by another player (by legacy PlayerID).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param PlayerID Legacy player id of the target player
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListOtherPlayersPublicFiles(const FString& ForPlayerWithUlid, const int32 PlayerID, const FLootLockerFileListBP& OnCompleteBP);

    /**
     Retrieve metadata (including access URL) for a single file.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param FileID File id (retrieved from upload response or ListFiles)
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetSingleFile(const FString& ForPlayerWithUlid, const int32 FileID, const FLootLockerUploadFileBP& OnComplete);

    /**
     Permanently delete a file (irreversible).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param FileID File id to delete (from upload response or ListFiles)
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeletePlayerFile(const FString& ForPlayerWithUlid, const int32 FileID, const FLootLockerFileDeletedBP& OnComplete);

    /**
     List all revisions for a player file.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param FileID File id (retrieved from upload response or ListFiles)
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFileRevisions(const FString& ForPlayerWithUlid, const int32 FileID, const FLootLockerFileRevisionsBP& OnComplete);

    /**
     Get a specific revision of a player file by its revision ULID.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param FileID File id (retrieved from upload response or ListFiles)
     @param RevisionID The ULID of the revision to retrieve
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetFileRevision(const FString& ForPlayerWithUlid, const int32 FileID, const FString& RevisionID, const FLootLockerFileContentBP& OnComplete);

    /**
     Promote a specific revision to be the current (active) revision of a player file.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param FileID File id (retrieved from upload response or ListFiles)
     @param RevisionID The ULID of the revision to promote
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString PromoteFileRevision(const FString& ForPlayerWithUlid, const int32 FileID, const FString& RevisionID, const FLootLockerDefaultResponseBP& OnComplete);

    /**
     Get a player file by its key (upsert key).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Key The key of the file
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetFileByKey(const FString& ForPlayerWithUlid, const FString& Key, const FLootLockerUploadFileBP& OnComplete);

    /**
     List all revisions for a player file identified by its key.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Key The key of the file
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFileRevisionsByKey(const FString& ForPlayerWithUlid, const FString& Key, const FLootLockerFileRevisionsBP& OnComplete);

    /**
     Get a specific revision of a player file by its key and revision ULID.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Key The key of the file
     @param RevisionID The ULID of the revision to retrieve
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetFileRevisionByKey(const FString& ForPlayerWithUlid, const FString& Key, const FString& RevisionID, const FLootLockerFileContentBP& OnComplete);

    /**
     Promote a specific revision to be the current (active) revision of a player file identified by its key.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Key The key of the file
     @param RevisionID The ULID of the revision to promote
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString PromoteFileRevisionByKey(const FString& ForPlayerWithUlid, const FString& Key, const FString& RevisionID, const FLootLockerDefaultResponseBP& OnComplete);

    /**
     Delete a player file by its key.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Key The key of the file to delete
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeletePlayerFileByKey(const FString& ForPlayerWithUlid, const FString& Key, const FLootLockerFileDeletedBP& OnComplete);

    /**
     Mints a short-lived signed download URL for a file the player owns.

     This is the only way to obtain a link for a gated file - one whose listing reports
     requires_download_link as true, which is how a private file reward is granted. The endpoint
     is not restricted to gated files: any file the player owns can be minted, so you can always
     ask for a fresh link instead of caching one.

     The link lives for 60 seconds and is a bearer credential: anyone holding it can download until
     it expires. Re-mint rather than cache or forward it. The link is not single-use.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param FileID File id (retrieved from upload response or ListFiles)
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Files", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateFileDownloadLink(const FString& ForPlayerWithUlid, const int32 FileID, const FLootLockerUploadFileBP& OnComplete);

    //==================================================
    // Player Progressions
    //==================================================

    /**
     List progressions the player is currently on (paginated).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Count Optional: Max number of entries to return (-1 = server default)
     @param After Optional: Pagination cursor (player progression id) to start after (use next_cursor / previous_cursor)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetPlayerProgressions(const FString& ForPlayerWithUlid, const int32 Count, const FString& After, const FLootLockerPaginatedPlayerProgressionsResponseBP& OnCompletedRequest);

    /**
     Get a single progression state for the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param ProgressionKey Key of the progression to fetch
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetPlayerProgression(const FString& ForPlayerWithUlid, const FString& ProgressionKey, const FLootLockerPlayerProgressionResponseBP& OnCompletedRequest);

    /**
     Add points to a player progression (may trigger rewards if thresholds crossed).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param ProgressionKey Key of the progression to increment
     @param Amount Number of points to add
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddPointsToPlayerProgression(const FString& ForPlayerWithUlid, const FString& ProgressionKey, const int32& Amount, const FLootLockerPlayerProgressionWithRewardsResponseBP& OnCompletedRequest);

    /**
     Subtract points from a player progression.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param ProgressionKey Key of the progression to decrement
     @param Amount Number of points to subtract
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SubtractPointsFromPlayerProgression(const FString& ForPlayerWithUlid, const FString& ProgressionKey, const int32& Amount, const FLootLockerPlayerProgressionWithRewardsResponseBP& OnCompletedRequest);

    /**
     Reset a player progression to its initial state.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param ProgressionKey Key of the progression to reset
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ResetPlayerProgression(const FString& ForPlayerWithUlid, const FString& ProgressionKey, const FLootLockerPlayerProgressionWithRewardsResponseBP& OnCompletedRequest);

    /**
     Delete a player progression (removes progress data for that progression).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param ProgressionKey Key of the progression to delete
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeletePlayerProgression(const FString& ForPlayerWithUlid, const FString& ProgressionKey, const FLootLockerDeleteProgressionBP& OnCompletedRequest);

    /**
     List progressions for another specified player (paginated).

     @param ForPlayerWithUlid Optional: Execute for the calling player ULID (default player if empty)
     @param PlayerUlid ULID of the target player whose progressions to list
     @param Count Optional: Max number of entries to return (-1 = server default)
     @param After Optional: Pagination cursor id to start after
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersProgressions(const FString& ForPlayerWithUlid, const FString& PlayerUlid, const int32 Count, const FString& After, const FLootLockerPaginatedPlayerProgressionsResponseBP& OnCompletedRequest);

    /**
     Get a single progression state for another specified player.

     @param ForPlayerWithUlid Optional: Execute for the calling player ULID (default player if empty)
     @param PlayerUlid ULID of the target player
     @param ProgressionKey Key of the progression to fetch
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Player Progressions", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersProgression(const FString& ForPlayerWithUlid, const FString& PlayerUlid, const FString& ProgressionKey, const FLootLockerPlayerProgressionResponseBP& OnCompletedRequest);

    //==================================================
    // Heroes
    //==================================================

    /**
     List all game hero templates (heroes available in the title) including names and character info.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetGameHeroes(const FString& ForPlayerWithUlid, const FLootLockerGameHeroListBP& OnCompleteBP);

    /**
     List heroes owned by the current player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListPlayerHeroes(const FString& ForPlayerWithUlid, const FLootLockerHeroListBP& OnCompleteBP);

    /**
     List heroes owned by another player identified by SteamID64.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param SteamID64 SteamID64 of the target player
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListOtherPlayersHeroesBySteamID64(const FString& ForPlayerWithUlid, const int64 SteamID64, const FLootLockerHeroListBP& OnCompleteBP);

    /**
     Create a hero for the player from a game hero template.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Request containing game hero template id and hero name
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateHero(const FString& ForPlayerWithUlid, const FLootLockerCreateHeroRequest& Request, const FLootLockerPlayerHeroBP& OnCompleteBP);

    /**
     Create a hero from a game hero template including variation and optional default flag.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Request including template id, hero name, variation id and default flag
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateHeroWithVariation(const FString& ForPlayerWithUlid, const FLootLockerCreateHeroWithVariationRequest& Request, const FLootLockerPlayerHeroBP& OnCompleteBP);

    /**
     Get information about a specific hero owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero to fetch
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetHero(const FString& ForPlayerWithUlid, const int32 HeroID, const FLootLockerPlayerHeroBP& OnCompleteBP);

    /**
     Get the default hero for another player identified by SteamID64.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param SteamID64 SteamID64 of the target player
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersDefaultHeroBySteamID64(const FString& ForPlayerWithUlid, const int32 SteamID64, const FLootLockerPlayerHeroBP& OnCompleteBP);

    /**
     Update a hero's name and/or mark it as the player's default hero.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero to update
     @param Request Request specifying new name and default flag
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UpdateHero(const FString& ForPlayerWithUlid, const int32 HeroID, const FLootLockerUpdateHeroRequest& Request, const FLootLockerPlayerHeroBP& OnCompleteBP);

    /**
     Delete a hero owned by the player (irreversible; hero inventory items are returned to general inventory, loadout reset).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero to delete
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteHero(const FString& ForPlayerWithUlid, const int32 HeroID, const FLLHeroDefaultResponseBP& OnCompleteBP);

    /**
     List asset instances equipped/owned by a specific hero (first page only; endpoint is paginated server-side).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetHeroInventory(const FString& ForPlayerWithUlid, const int32 HeroID, const FPInventoryResponseBP& OnCompleteBP);

    /**
     Get the loadout (equipped items) for a hero owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetHeroLoadout(const FString& ForPlayerWithUlid, const int32 HeroID, const FHeroLoadoutReseponseBP& OnCompleteBP);

    /**
     Get the loadout for another player's hero.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersHeroLoadout(const FString& ForPlayerWithUlid, const int32 HeroID, const FHeroLoadoutReseponseBP& OnCompleteBP);

    /**
     Equip an existing asset instance to a hero owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero
     @param AssetInstanceID Id of the asset instance to equip
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddAssetToHeroLoadout(const FString& ForPlayerWithUlid, const int32 HeroID, const int32 AssetInstanceID, const FHeroLoadoutReseponseBP& OnCompleteBP);

    /**
     Equip a global asset (default variation) directly to a hero owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero
     @param AssetID Id of the global asset
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddGlobalAssetToHeroLoadout(const FString& ForPlayerWithUlid, const int32 HeroID, const int32 AssetID, const FHeroLoadoutReseponseBP& OnCompleteBP);

    /**
     Equip a specific global asset variation to a hero owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero
     @param AssetID Id of the global asset
     @param AssetVariationID Variation id of the global asset
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddGlobalAssetVariationToHeroLoadout(const FString& ForPlayerWithUlid, const int32 HeroID, const int32 AssetID, const int32 AssetVariationID, const FHeroLoadoutReseponseBP& OnCompleteBP);

    /**
     Unequip an asset instance from a hero owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param HeroID Id of the hero
     @param AssetInstanceID Id of the asset instance to unequip
     @param OnCompleteBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Heroes", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RemoveAssetToHeroLoadout(const FString& ForPlayerWithUlid, const int32 HeroID, const int32 AssetInstanceID, const FHeroLoadoutReseponseBP& OnCompleteBP);

    //==================================================
    // Characters
    //==================================================

    /**
     List loadouts for all characters owned by the player including basic character info.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetCharacterLoadoutRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCharacterLoadout(const FString& ForPlayerWithUlid, const FPCharacterLoadoutResponseBP& OnGetCharacterLoadoutRequestCompleted);

    /**
     Update a character's name and/or mark it as the default character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character to update
     @param IsDefault Whether this character should become default
     @param Name New character name (can be unchanged)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UpdateCharacter(const FString& ForPlayerWithUlid, int CharacterId, bool IsDefault, FString Name, const FPCharacterLoadoutResponseBP& OnCompletedRequest);

    /**
     Create a character of a specified type and name (optionally set as default).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param IsDefault Whether the new character should be default
     @param CharacterName Name of the character
     @param CharacterTypeId Id of the character type (see ListCharacterTypes)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateCharacter(const FString& ForPlayerWithUlid, bool IsDefault, FString CharacterName, int CharacterTypeId, const FPCharacterLoadoutResponseBP& OnCompletedRequestBP);

    /**
     Delete a character by id (irreversible) and free associated loadout slots/items back to inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character to delete
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteCharacter(const FString& ForPlayerWithUlid, int CharacterId, const FPCharacterDefaultResponseBP& OnCompletedRequestBP);

    /**
     List character types configured for your game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListCharacterTypes(const FString& ForPlayerWithUlid, const FPLootLockerListCharacterTypesResponseBP& OnCompletedRequestBP);

    /**
     List characters owned by the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListPlayerCharacters(const FString& ForPlayerWithUlid, const FPLootLockerListPlayerCharactersResponseBP& OnCompletedRequestBP);
    /**
     Equip an asset instance to the player's default character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param InstanceId Asset instance id to equip
     @param OnEquipAssetToDefaultCharacterRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString EquipAssetToDefaultCharacter(const FString& ForPlayerWithUlid, int InstanceId, const FPCharacterDefaultResponseBP& OnEquipAssetToDefaultCharacterRequestCompleted);

    /**
     Equip an asset (by asset id and variation) to a specific character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character to equip
     @param AssetId Asset id to equip
     @param AssetVariationId Variation id of the asset
     @param OnEquipAssetToCharacterByIdRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString EquipAssetToCharacterById(const FString& ForPlayerWithUlid, int CharacterId, int AssetId, int AssetVariationId, const FPCharacterDefaultResponseBP& OnEquipAssetToCharacterByIdRequestCompleted);

    /**
     Equip an asset instance to a specific character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character to equip
     @param InstanceId Asset instance id to equip
     @param OnEquipAssetToCharacterByIdRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString EquipAssetToCharacterByIdAndInstance(const FString& ForPlayerWithUlid, int CharacterId, int InstanceId, const FPCharacterDefaultResponseBP& OnEquipAssetToCharacterByIdRequestCompleted);

    /**
     Unequip an asset instance from the default character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param InstanceId Asset instance id to unequip
     @param OnUnEquipAssetToDefaultCharacterRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UnEquipAssetToDefaultCharacter(const FString& ForPlayerWithUlid, int InstanceId, const FPCharacterDefaultResponseBP& OnUnEquipAssetToDefaultCharacterRequestCompleted);

    /**
     Unequip an asset instance from a specific character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character
     @param InstanceId Asset instance id to unequip
     @param OnUnEquipAssetToCharacterByIdRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UnEquipAssetToCharacterById(const FString& ForPlayerWithUlid, int CharacterId, int InstanceId, const  FPCharacterDefaultResponseBP& OnUnEquipAssetToCharacterByIdRequestCompleted);


    /**
     Get the asset instances currently equipped on the player's default character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetCurrentLoadoutToDefaultCharacterRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCurrentLoadoutToDefaultCharacter(const FString& ForPlayerWithUlid, const FPCharacterLoadoutResponseBP& OnGetCurrentLoadoutToDefaultCharacterRequestCompleted);

    /**
     Get the default character loadout for another player identified by a platform-specific id.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OtherPlayerId Platform-specific id of the target player
     @param OnGetOtherPlayersCurrentLoadoutToDefaultCharacterRequestCompleted Delegate for handling the server response
     @param OtherPlayerPlatform Optional: Platform the id refers to (if different than current)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersCurrentLoadoutToDefaultCharacter(const FString& ForPlayerWithUlid, FString OtherPlayerId, const FPCharacterLoadoutResponseBP& OnGetOtherPlayersCurrentLoadoutToDefaultCharacterRequestCompleted, const FString& OtherPlayerPlatform = FString(TEXT("")));

    /**
     List equipable contexts (slots/categories) for the player's default character.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetEquipableContextsToDefaultCharacterRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetEquipableContextsToDefaultCharacter(const FString& ForPlayerWithUlid, const FContextDelegateBP& OnGetEquipableContextsToDefaultCharacterRequestCompleted);

    /**
     List equipable contexts for another player's character by character id.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OtherCharacterId Target character id
     @param OnGetEquipableContextsByCharacterIdRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetEquipableContextsByCharacterId(const FString& ForPlayerWithUlid, int OtherCharacterId, const FContextDelegateBP& OnGetEquipableContextsByCharacterIdRequestCompleted);

    /**
     Get character loadouts for another player by platform-specific id.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OtherPlayerId Platform-specific id of the target player
     @param OtherPlayerPlatform Optional: Platform the id refers to (if differing)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid,OtherPlayerPlatform", ForPlayerWithUlid="", OtherPlayerPlatform=""))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersCharacterLoadouts(const FString& ForPlayerWithUlid, const FString& OtherPlayerId, const FString& OtherPlayerPlatform, const FPCharacterLoadoutResponseBP& OnCompletedRequest);

    /**
     Get character loadouts for another player by their public UID.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OtherPlayerUid Public UID of the target player
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Characters", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersCharacterLoadoutsByUid(const FString& ForPlayerWithUlid, const FString& OtherPlayerUid, const FPCharacterLoadoutResponseBP& OnCompletedRequest);


    //==================================================
    // Character Progressions
    //==================================================

    /**
     List character progressions the character is currently on (paginated).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character
     @param Count Optional: Number of entries to return (-1 = server default)
     @param After Optional: Cursor id to continue pagination (use next_cursor/previous_cursor)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Character Progressions", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCharacterProgressions(const FString& ForPlayerWithUlid, const int32& CharacterId, const int32 Count, const FString& After, const FLootLockerPaginatedCharacterProgressionsResponseBP& OnCompletedRequest);

    /**
     Get a specific progression for the character by progression key.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character
     @param ProgressionKey Progression key to fetch
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Character Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCharacterProgression(const FString& ForPlayerWithUlid, const int32& CharacterId, const FString& ProgressionKey, const FLootLockerCharacterProgressionResponseBP& OnCompletedRequest);

    /**
     Add points to a character progression and return any newly earned rewards.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character
     @param ProgressionKey Progression key to modify
     @param Amount Points to add (positive integer)
     @param OnCompletedRequest Delegate for handling the server response (includes rewards)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Character Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddPointsToCharacterProgression(const FString& ForPlayerWithUlid, const int32& CharacterId, const FString& ProgressionKey, const int32& Amount, const FLootLockerCharacterProgressionWithRewardsResponseBP& OnCompletedRequest);

    /**
     Subtract points from a character progression (clamped at zero) and return any adjusted reward state.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character
     @param ProgressionKey Progression key to modify
     @param Amount Points to subtract (positive integer)
     @param OnCompletedRequest Delegate for handling the server response (includes rewards)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Character Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SubtractPointsFromCharacterProgression(const FString& ForPlayerWithUlid, const int32& CharacterId, const FString& ProgressionKey, const int32& Amount, const FLootLockerCharacterProgressionWithRewardsResponseBP& OnCompletedRequest);

    /**
     Reset a character progression to its initial state and return resulting reward changes.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character
     @param ProgressionKey Progression key to reset
     @param OnCompletedRequest Delegate for handling the server response (includes rewards)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Character Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ResetCharacterProgression(const FString& ForPlayerWithUlid, const int32& CharacterId, const FString& ProgressionKey, const FLootLockerCharacterProgressionWithRewardsResponseBP& OnCompletedRequest);

    /**
     Delete a character progression entirely (progress and rewards association removed).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param CharacterId Id of the character
     @param ProgressionKey Progression key to delete
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Character Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteCharacterProgression(const FString& ForPlayerWithUlid, const int32& CharacterId, const FString& ProgressionKey, const FLootLockerDeleteProgressionBP& OnCompletedRequest);

    //==================================================
    // Persistent Storage
    //==================================================

    /**
     Retrieve all key/value pairs stored for the player (may be large; prefer metadata for new integrations).

     Note: Player Persistent Storage is being superseded by Player Metadata. Prefer Player Metadata unless already deeply integrated.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnPersistentStorageItemsRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Persistent Storage", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetEntirePersistentStorage(const FString& ForPlayerWithUlid, const FPersistentStorageItemsResponseDelegateBP& OnPersistentStorageItemsRequestCompleted);

    /**
     Get a single key/value pair from the player's persistent storage.

     Note: Player Persistent Storage is being superseded by Player Metadata. Prefer Player Metadata unless already deeply integrated.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Key Key to retrieve
     @param OnPersistentStorageItemRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Persistent Storage", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetItemFromPersistentStorage(const FString& ForPlayerWithUlid, const FString& Key, const FPersistentStorageItemResponseDelegateBP& OnPersistentStorageItemRequestCompleted);

    /**
     Create or update multiple key/value pairs in player persistent storage.

     Note: Player Persistent Storage is being superseded by Player Metadata. Prefer Player Metadata unless already deeply integrated.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Items Array of items to create or update
     @param OnPersistentStorageItemsAddRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Persistent Storage", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddItemsToPersistentStorage(const FString& ForPlayerWithUlid, FLootLockerPersistentStorageItems Items, const FPersistentStorageItemsResponseDelegateBP& OnPersistentStorageItemsAddRequestCompleted);

    /**
     Create or update a single key/value pair in player persistent storage.

     Note: Player Persistent Storage is being superseded by Player Metadata. Prefer Player Metadata unless already deeply integrated.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Item Item to create or update
     @param OnPersistentStorageItemAddRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Persistent Storage", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddItemToPersistentStorage(const FString& ForPlayerWithUlid, FLootLockerPersistentStorageItem Item, const FPersistentStorageItemResponseDelegateBP& OnPersistentStorageItemAddRequestCompleted);

    /**
     Delete a key/value pair from player persistent storage.

     Note: Player Persistent Storage is being superseded by Player Metadata. Prefer Player Metadata unless already deeply integrated.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Key Key to delete
     @param OnPersistentStorageItemDeleteRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Persistent Storage", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteItemFromPersistentStorage(const FString& ForPlayerWithUlid, const FString& Key, const FPersistentStorageItemsResponseDelegateBP& OnPersistentStorageItemDeleteRequestCompleted);

    /**
     Read another player's public key/value persistent storage (public items only).

     Note: Player Persistent Storage is being superseded by Player Metadata. Prefer Player Metadata unless already deeply integrated.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param PlayerId Player id or public UID
     @param OnGetPlayerPersistentStorageRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Persistent Storage", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetPlayerPersistentStorage(const FString& ForPlayerWithUlid, const FString& PlayerId, const  FPersistentStorageItemsResponseDelegateBP& OnGetPlayerPersistentStorageRequestCompleted);

    //==================================================
    // Assets
    //==================================================

    /**
     List all asset contexts configured for the game.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetContextsRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetContexts(const FString& ForPlayerWithUlid, const FContextDelegateBP& OnGetContextsRequestCompleted);

    /**
     Retrieve assets in paginated form with optional filtering.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetAssetsRequestCompleted Delegate for handling the server response
     @param StartFromIndex Optional: Index to start from (default 0)
     @param ItemsCount Optional: Number of items (50-200, default 50)
     @param AssetFilter Optional: Filter enum for asset type (default None)
     @param Context Optional: Context id to restrict results (default 0 = all)
     @param IncludeUGC Optional: Include user generated assets (default false)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAssets(const FString& ForPlayerWithUlid, const FAssetsResponseDelegateBP& OnGetAssetsRequestCompleted, int StartFromIndex = 0, int ItemsCount = 50, ELootLockerAssetFilter AssetFilter = ELootLockerAssetFilter::None, int Context = 0, bool IncludeUGC = false);

    /**
     Retrieve specific assets by id list (non-paginated).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetIds Asset ids to fetch
     @param OnGetAssetsByIdsRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAssetsByIds(const FString& ForPlayerWithUlid, const TArray<int>& AssetIds, const FAssetsResponseDelegateBP& OnGetAssetsByIdsRequestCompleted);

    /**
     List all default asset bones and any binding overrides.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetAssetBonesRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAssetBones(const FString& ForPlayerWithUlid, const  FAssetBonesResponseDelegateBP& OnGetAssetBonesRequestCompleted);

    /**
     List the player's favourite asset indices.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetFavouriteAssetIndicesRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetFavouriteAssetIndices(const FString& ForPlayerWithUlid, const FGetFavouriteAssetIndicesResponseDelegateBP& OnGetFavouriteAssetIndicesRequestCompleted);

    /**
     Add an asset to the player's favourites list.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetId Asset id to add
     @param OnAddAssetToFavouritesRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddAssetToFavourites(const FString& ForPlayerWithUlid, int AssetId, const FGetFavouriteAssetIndicesResponseDelegateBP& OnAddAssetToFavouritesRequestCompleted);

    /**
     Remove an asset from the player's favourites list.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetId Asset id to remove
     @param OnRemoveAssetFromFavouritesRequestCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RemoveAssetFromFavourites(const FString& ForPlayerWithUlid, int AssetId, const  FGetFavouriteAssetIndicesResponseDelegateBP& OnRemoveAssetFromFavouritesRequestCompleted);

    /**
     List universal assets (global across game) with cursor pagination.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param After Optional: Last universal asset id to start after (cursor)
     @param ItemsCount Number of items to return (50-200)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetUniversalAssets(const FString& ForPlayerWithUlid, int After, int ItemsCount, const FUniversalAssetResponseDelegateBP& OnCompletedRequest);

    /**
     Grant an asset (optionally with variation or rental option) to the player's inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetID Asset id to grant
     @param AssetVariationID Optional: Variation id (0 for none)
     @param AssetRentalOptionID Optional: Rental option id (0 for none)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GrantAssetWithVariationToPlayerInventory(const FString& ForPlayerWithUlid, const int AssetID, const int AssetVariationID, const int AssetRentalOptionID, const FGrantAssetResponseDelegateBP& OnCompletedRequest);

    /**
     Grant a base asset (no variation or rental) to the player's inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetID Asset id to grant
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GrantAssetToPlayerInventory(const FString& ForPlayerWithUlid, const int AssetID, const FGrantAssetResponseDelegateBP& OnCompletedRequest) {
        return GrantAssetWithVariationToPlayerInventory(ForPlayerWithUlid, AssetID, 0, 0, OnCompletedRequest);
    }

    /**
     List assets using default server parameters (no filters) returning a lightweight subset of fields.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListAssetsWithDefaultParameters(const FString& ForPlayerWithUlid, const FListSimpleAssetsResponseDelegateBP& OnCompletedRequest);

    /**
     List assets with a configurable projection (include/exclude fields, filters, ordering, pagination) for optimized payloads.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Request Field selection and filter configuration
     @param PerPage Optional: Page size (0 = no pagination)
     @param Page Optional: Page index (0 = no pagination)
     @param OrderBy Optional: Field to order by (unordered if unset)
     @param OrderDirection Optional: Ascending/Descending (unordered if unset)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets", meta = (AdvancedDisplay = "PerPage,Page,OrderBy,OrderDirection,ForPlayerWithUlid", PerPage=0,Page=0,ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListAssets(const FString& ForPlayerWithUlid, const FLootLockerListSimpleAssetsRequest& Request, int PerPage, int Page, ELootLockerOrderAssetListBy OrderBy, ELootLockerOrderAssetListDirection OrderDirection, const FListSimpleAssetsResponseDelegateBP& OnCompletedRequest);

    //==================================================
    // Asset Instances
    //==================================================

    /**
     List all key/value storage entries attached to an asset instance.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Asset instance id
     @param OnGetAllKeyValuePairsForAssetInstanceCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAllKeyValuePairsForAssetInstance(const FString& ForPlayerWithUlid, int AssetInstanceId, const  FAssetInstanceStorageItemsResponseDelegateBP& OnGetAllKeyValuePairsForAssetInstanceCompleted);

    /**
     Get a single key/value storage entry by id for an asset instance.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Asset instance id
     @param StorageItemId Storage (key/value) entry id
     @param OnGetAKeyValuePairByIdForAssetInstanceCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAKeyValuePairByIdForAssetInstance(const FString& ForPlayerWithUlid, int AssetInstanceId, int StorageItemId, const FAssetInstanceStorageItemResponseDelegateBP& OnGetAKeyValuePairByIdForAssetInstanceCompleted);

    /**
     Create a new key/value storage entry for an asset instance.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Asset instance id
     @param Item Key/value entry to create
     @param OnCreateAKeyValuePairForAssetInstanceCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateAKeyValuePairForAssetInstance(const FString& ForPlayerWithUlid, int AssetInstanceId, const FLootLockerAssetInstanceStorageItem& Item, const FAssetInstanceStorageItemsResponseDelegateBP& OnCreateAKeyValuePairForAssetInstanceCompleted);

    /**
     Bulk update or add multiple key/value storage entries for an asset instance.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Asset instance id
     @param Items Entries to upsert
     @param OnUpdateOneOrMoreKeyValuePairForAssetInstanceCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UpdateOneOrMoreKeyValuePairForAssetInstance(const FString& ForPlayerWithUlid, int AssetInstanceId, FLootLockerAssetInstanceStorageItems Items, const FAssetInstanceStorageItemsResponseDelegateBP& OnUpdateOneOrMoreKeyValuePairForAssetInstanceCompleted);

    /**
     Update a single key/value storage entry for an asset instance by entry id.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Asset instance id
     @param StorageItemId Storage entry id to update
     @param Item Updated entry data
     @param OnUpdateAKeyValuePairByIdForAssetInstanceCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UpdateAKeyValuePairByIdForAssetInstance(const FString& ForPlayerWithUlid, int AssetInstanceId, int StorageItemId, const FLootLockerAssetInstanceStorageItem Item, const FAssetInstanceStorageItemResponseDelegateBP& OnUpdateAKeyValuePairByIdForAssetInstanceCompleted);

    /**
     Delete a key/value storage entry from an asset instance by entry id.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Asset instance id
     @param StorageItemId Storage entry id to delete
     @param OnDeleteAKeyValuePairByIdForAssetInstanceCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteAKeyValuePairByIdForAssetInstance(const FString& ForPlayerWithUlid, int AssetInstanceId, int StorageItemId, const FAssetInstanceStorageItemsResponseDelegateBP& OnDeleteAKeyValuePairByIdForAssetInstanceCompleted);

    /**
     Inspect a loot box asset instance to view potential contents and drop rates (non-destructive).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Loot box asset instance id
     @param OnInspectLootBoxCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString InspectLootBox(const FString& ForPlayerWithUlid, int AssetInstanceId, const  FLootBoxContentResponseDelegateBP& OnInspectLootBoxCompleted);

    /**
     Open (consume) a loot box asset instance and grant its awarded contents to the player's inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceId Loot box asset instance id
     @param OnOpenLootBoxCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString OpenLootBox(const FString& ForPlayerWithUlid, int AssetInstanceId, const FOpenLootBoxResponseDelegateBP& OnOpenLootBoxCompleted);

    /**
     Permanently delete an asset instance from the player's inventory.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetInstanceID Asset instance id to delete
     @param OnCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Assets Instances", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteAssetInstanceFromPlayerInventory(const FString& ForPlayerWithUlid, int AssetInstanceID, const FDeleteAssetInstanceResponseDelegateBP& OnCompleted);

    //==================================================
    // User Generated Content
    //==================================================

    /**
     Create an asset candidate (initial draft before adding files and finalizing).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetCandidateData Candidate data payload (title, description, etc.)
     @param OnCreateAssetCandidateCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateAssetCandidate(const FString& ForPlayerWithUlid, const FLootLockerCreateAssetCandidateData& AssetCandidateData, const FCreateAssetCandidateResponseDelegateBP& OnCreateAssetCandidateCompleted);

    /**
     Create an asset candidate and immediately mark it as completed (single-step publish flow).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetCandidateData Candidate data payload
     @param OnCreateAssetCandidateCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateAssetCandidateAndMarkComplete(const FString& ForPlayerWithUlid, const FLootLockerCreateAssetCandidateData& AssetCandidateData, const FCreateAssetCandidateResponseDelegateBP& OnCreateAssetCandidateCompleted);

    /**
     Update an existing asset candidate (metadata edits before completion).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetCandidateId Asset candidate id
     @param AssetCandidateData Updated candidate data
     @param OnUpdateAssetCandidateCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UpdateAssetCandidate(const FString& ForPlayerWithUlid, int AssetCandidateId, const FLootLockerUpdateAssetCandidateData& AssetCandidateData, const FAssetCandidateResponseDelegateBP& OnUpdateAssetCandidateCompleted);

    /**
     Delete an asset candidate (removes draft and associated files).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetCandidateId Asset candidate id
     @param OnDeleteAssetCandidateCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteAssetCandidate(const FString& ForPlayerWithUlid, int AssetCandidateId, const FResponseCallbackBP& OnDeleteAssetCandidateCompleted);

    /**
     List all asset candidates created by or visible to the player.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param OnGetAllAssetCandidatesCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAllAssetCandidates(const FString& ForPlayerWithUlid, const FAssetCandidatesResponseDelegateBP& OnGetAllAssetCandidatesCompleted);

    /**
     Get a single asset candidate by id.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetCandidateId Asset candidate id
     @param OnGetAssetCandidateCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAssetCandidate(const FString& ForPlayerWithUlid, int AssetCandidateId, const FAssetCandidateResponseDelegateBP& OnGetAssetCandidateCompleted);

    /**
     Add a file to an asset candidate (uploads binary under specified purpose).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetCandidateId Asset candidate id
     @param FilePath Absolute path to the file to upload
     @param FilePurpose Purpose classification for the file
     @param OnAddFileToAssetCandidateCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddFileToAssetCandidate(const FString& ForPlayerWithUlid, int AssetCandidateId, const FString& FilePath, ELootLockerAssetFilePurpose FilePurpose, const FAssetCandidateResponseDelegateBP& OnAddFileToAssetCandidateCompleted);

    /**
     Remove a previously uploaded file from an asset candidate.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param AssetCandidateId Asset candidate id
     @param FileId File id to remove
     @param OnDeleteFileFromAssetCandidateCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | User Generated Content", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteFileFromAssetCandidate(const FString& ForPlayerWithUlid, int AssetCandidateId, int FileId, const FResponseCallbackBP& OnDeleteFileFromAssetCandidateCompleted);

    //==================================================
    // Progressions
    //==================================================

    /**
     List game progressions (paginated).

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param Count Optional: Number of entries to return (-1 = server default)
     @param After Optional: Cursor id to continue pagination (use next_cursor/previous_cursor)
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Progressions", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetProgressions(const FString& ForPlayerWithUlid, const int32 Count, const FString& After, const FLootLockerPaginatedProgressionsResponseBP& OnCompletedRequest);

    /**
     Get a single progression definition by key.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param ProgressionKey Progression key to fetch
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetProgression(const FString& ForPlayerWithUlid, const FString& ProgressionKey, const FLootLockerProgressionResponseBP& OnCompletedRequest);

    /**
     List tiers of a progression (paginated) to inspect level thresholds and rewards.

     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @param ProgressionKey Progression key whose tiers to list
     @param Count Optional: Number of tier entries (-1 = server default)
     @param After Optional: Cursor (tier id) to continue pagination
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Progressions", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = -1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetProgressionTiers(const FString& ForPlayerWithUlid, const FString& ProgressionKey, const int32 Count, const int32 After, const FLootLockerPaginatedProgressionTiersResponseBP& OnCompletedRequest);

    //==================================================
    // Instance Progressions
    //==================================================

    /**
     Returns multiple progressions the asset instance is currently on.
     List progressions attached to an asset instance (cursor pagination).
    
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param AssetInstanceId Id of the asset instance to fetch progressions for
     @param Count Optional: Number of entries to return. Use -1 to use the server default
     @param After Optional: Cursor id of the last received instance progression. Use next_cursor or previous_cursor from a prior response
     @param OnCompletedRequestBP Delegate for handling the response (FLootLockerPaginatedInstanceProgressionsResponse)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Instance Progressions", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetInstanceProgressions(const FString& ForPlayerWithUlid, const int32 AssetInstanceId, const int32 Count, const FString& After, const FLootLockerPaginatedInstanceProgressionsResponseBP& OnCompletedRequestBP);

    /**
     Get a single progression for an asset instance.
    
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param AssetInstanceId Id of the asset instance
     @param ProgressionKey Key of the progression to fetch
     @param OnCompletedRequestBP Delegate for handling the response (FLootLockerInstanceProgressionResponse)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Instance Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetInstanceProgression(const FString& ForPlayerWithUlid, const int32 AssetInstanceId, const FString& ProgressionKey, const FLootLockerInstanceProgressionResponseBP& OnCompletedRequestBP);

    /**
     Add points to an instance progression (may trigger rewards).
    
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param AssetInstanceId Id of the asset instance
     @param ProgressionKey Key of the progression to add points to
     @param Amount Number of points to add
     @param OnCompletedRequestBP Delegate for handling the response (FLootLockerInstanceProgressionWithRewardsResponse)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Instance Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AddPointsToInstanceProgression(const FString& ForPlayerWithUlid, const int32 AssetInstanceId, const FString& ProgressionKey, const int32 Amount, const FLootLockerInstanceProgressionWithRewardsResponseBP& OnCompletedRequestBP);

    /**
     Subtract points from an instance progression (may adjust completed tiers).
    
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param AssetInstanceId Id of the asset instance
     @param ProgressionKey Key of the progression to subtract points from
     @param Amount Number of points to subtract
     @param OnCompletedRequestBP Delegate for handling the response (FLootLockerInstanceProgressionWithRewardsResponse)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Instance Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SubtractPointsFromInstanceProgression(const FString& ForPlayerWithUlid, const int32 AssetInstanceId, const FString& ProgressionKey, const int32 Amount, const FLootLockerInstanceProgressionWithRewardsResponseBP& OnCompletedRequestBP);

    /**
     Reset an instance progression to its initial state (may re‑issue initial rewards).
    
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param AssetInstanceId Id of the asset instance
     @param ProgressionKey Key of the progression to reset
     @param OnCompletedRequestBP Delegate for handling the response (FLootLockerInstanceProgressionWithRewardsResponse)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Instance Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ResetInstanceProgression(const FString& ForPlayerWithUlid, const int32 AssetInstanceId, const FString& ProgressionKey, const FLootLockerInstanceProgressionWithRewardsResponseBP& OnCompletedRequestBP);

    /**
     Delete an instance progression permanently.
    
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param AssetInstanceId Id of the asset instance
     @param ProgressionKey Key of the progression to delete
     @param OnCompletedRequestBP Delegate for handling the response (FLootLockerResponse)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Instance Progressions", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteInstanceProgression(const FString& ForPlayerWithUlid, const int32 AssetInstanceId, const FString& ProgressionKey, const FLootLockerDeleteProgressionBP& OnCompletedRequestBP);

    //==================================================
    // Maps
    //==================================================

    /**
      List available maps for the game.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param OnGetMapsCompleted Delegate for handling the server response (maps list)
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Maps", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetMaps(const FString& ForPlayerWithUlid, const FGetMapsResponseDelegateBP& OnGetMapsCompleted);

    //==================================================
    // Purchases
    //==================================================

    /**
      Activate a purchased rental asset instance for the player.
     
      Once a rental asset is purchased it must be activated before it becomes usable.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param AssetInstanceId Id of the rental asset instance to activate
      @param OnActivateRentalAssetCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ActivateRentalAsset(const FString& ForPlayerWithUlid, int AssetInstanceId, const FActivateRentalAssetResponseDelegateBP& OnActivateRentalAssetCompleted);

    /**
      Purchase a single catalog item using a specified wallet.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param WalletId Id of the wallet to charge
      @param CatalogItemListingId Listing id of the catalog item to purchase
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString LootLockerPurchaseSingleCatalogItem(const FString& ForPlayerWithUlid, const FString& WalletId, const FString& CatalogItemListingId, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Purchase one or more catalog items (with quantities) using a specified wallet.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param WalletId Id of the wallet to charge
      @param ItemsToPurchase Items and quantities to purchase
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString LootLockerPurchaseCatalogItems(const FString& ForPlayerWithUlid, const FString& WalletId, const TArray<FLootLockerCatalogItemAndQuantityPair> ItemsToPurchase, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem an Apple App Store purchase for the current player.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param TransactionId Id of the successful App Store transaction
      @param Sandboxed Optional: Redeem against the App Store sandbox environment
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "Sandboxed,ForPlayerWithUlid", Sandboxed = false, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemAppleAppStorePurchaseForPlayer(const FString& ForPlayerWithUlid, const FString& TransactionId, bool Sandboxed, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem an Apple App Store purchase for a class owned by the player.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param TransactionId Id of the successful App Store transaction
      @param ClassId Id of the class to receive the entitlement
      @param Sandboxed Optional: Redeem against the App Store sandbox environment
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "Sandboxed,ForPlayerWithUlid", Sandboxed = false, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemAppleAppStorePurchaseForClass(const FString& ForPlayerWithUlid, const int ClassId, const FString& TransactionId, bool Sandboxed, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem a Google Play purchase for the current player.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param ProductId Id of the purchased product
      @param PurchaseToken Purchase token provided by Google Play
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemGooglePlayStorePurchaseForPlayer(const FString& ForPlayerWithUlid, const FString& ProductId, const FString& PurchaseToken, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem a Google Play purchase for a class owned by the player.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param ClassId Id of the class to receive the entitlement
      @param ProductId Id of the purchased product
      @param PurchaseToken Purchase token provided by Google Play
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemGooglePlayStorePurchaseForClass(const FString& ForPlayerWithUlid, const int ClassId, const FString& ProductId, const FString& PurchaseToken, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem Epic Games Store entitlements for the current player.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param AccountId Epic Account Id that owns the entitlements
      @param BearerToken Epic bearer/auth token allowing backend verification (Server Auth Ticket)
      @param EntitlementIds Ids of the entitlements to redeem
      @param SandboxId Epic sandbox id configured for the game
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemEpicStorePurchase(const FString& ForPlayerWithUlid, const FString& AccountId, const FString& BearerToken, const TArray<FString>& EntitlementIds, const FString& SandboxId, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem Epic Games Store entitlements for a character owned by the player.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param CharacterId Ulid of the character receiving the entitlements
      @param AccountId Epic Account Id that owns the entitlements
      @param BearerToken Epic bearer/auth token allowing backend verification (Server Auth Ticket)
      @param EntitlementIds Ids of the entitlements to redeem
      @param SandboxId Epic sandbox id configured for the game
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemEpicStorePurchaseForCharacter(const FString& ForPlayerWithUlid, const FString& CharacterId, const FString& AccountId, const FString& BearerToken, const TArray<FString>& EntitlementIds, const FString& SandboxId, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Get an Xbox service ticket that can be used to redeem an Xbox Store purchase.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetXboxServiceTicket(const FString& ForPlayerWithUlid, const FLootLockerXboxServiceTicketResponseBP& OnCompletedRequest);

    /**
      Redeem a purchase made towards the Xbox Store for the current player.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
      @param UserCollectionsId The Xbox user collections ID (JWT) identifying the user
      @param ProductId The Xbox Store product id to redeem
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemXboxStorePurchaseForPlayer(const FString& ForPlayerWithUlid, const FString& UserCollectionsId, const FString& ProductId, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem a purchase made towards the Xbox Store for a class owned by the player.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
      @param ClassId The id of the class to redeem this purchase for
      @param UserCollectionsId The Xbox user collections ID (JWT) identifying the user
      @param ProductId The Xbox Store product id to redeem
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RedeemXboxStorePurchaseForClass(const FString& ForPlayerWithUlid, int ClassId, const FString& UserCollectionsId, const FString& ProductId, const FLootLockerDefaultResponseBP& OnCompletedRequest);

#ifdef LOOTLOCKER_BETA_PLAYSTATION_IAP
    /**
      Redeem a purchase that was made successfully towards the PlayStation Store for the current player
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
      @param TransactionId The transaction id from the PlayStation Store of the purchase to redeem
      @param AuthCode The authorization code from the PlayStation Store of the purchase to redeem
      @param EntitlementLabel The entitlement label configured in the NP service for the entitlement that this redemption relates to
      @param ServiceLabel Optional: The NP service label
      @param ServiceName Optional: The abbreviation of the service name of the ASM service ID service that was used when configuring the serviceIds. Possible Values: pssdc, cce. Default Value: pssdc
      @param Environment Optional: The id of the environment you wish to make the request against. Allowed values: 1, 8, 256
      @param UseCount Optional: The use count for this redemption
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    //UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid,ServiceLabel,ServiceName,Environment,UseCount", ForPlayerWithUlid="", ServiceLabel="", ServiceName="", Environment=-1, UseCount=-1))
    //static UPARAM(DisplayName = "RequestId") FString RedeemPlayStationStorePurchase(const FString& ForPlayerWithUlid, const FString& TransactionId, const FString& AuthCode, const FString& EntitlementLabel, const FString& ServiceLabel, const FString& ServiceName, const int Environment, const int UseCount, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Redeem a purchase that was made successfully towards the PlayStation Store for a character that the current player owns
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
      @param CharacterId The ulid of the character to redeem this purchase for
      @param TransactionId The transaction id from the PlayStation Store of the purchase to redeem
      @param AuthCode The authorization code from the PlayStation Store of the purchase to redeem
      @param EntitlementLabel The entitlement label configured in the NP service for the entitlement that this redemption relates to
      @param ServiceLabel Optional: The NP service label
      @param ServiceName Optional: The abbreviation of the service name of the ASM service ID service that was used when configuring the serviceIds. Possible Values: pssdc, cce. Default Value: pssdc
      @param Environment Optional: The id of the environment you wish to make the request against. Allowed values: 1, 8, 256
      @param UseCount Optional: The use count for this redemption
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    //UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid,ServiceLabel,ServiceName,Environment,UseCount", ForPlayerWithUlid="", ServiceLabel="", ServiceName="", Environment=-1, UseCount=-1))
    //static UPARAM(DisplayName = "RequestId") FString RedeemPlayStationStorePurchaseForCharacter(const FString& ForPlayerWithUlid, const FString& CharacterId, const FString& TransactionId, const FString& AuthCode, const FString& EntitlementLabel, const FString& ServiceLabel, const FString& ServiceName, const int Environment, const int UseCount, const FLootLockerDefaultResponseBP& OnCompletedRequest);
#endif

    /**
      Begin a Steam purchase for a catalog item (initiate entitlement creation).
     
      Steam IAP must be configured. Call this to create a pending entitlement in Steam. Poll status with QuerySteamPurchaseRedemptionStatus until Approved, then finalize with FinalizeSteamPurchaseRedemption.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param SteamId Steam user id making the purchase
      @param Currency Currency code to use
      @param Language Language code to use
      @param CatalogItemId LootLocker catalog item id to purchase
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString BeginSteamPurchaseRedemption(const FString& ForPlayerWithUlid, const FString& SteamId, const FString& Currency, const FString& Language, const FString& CatalogItemId, const FLootLockerBeginSteamPurchaseRedemptionDelegateBP& OnCompletedRequest);

    /**
      Begin a Steam purchase for a catalog item on a specific class.
     
      Same Steam purchase flow as BeginSteamPurchaseRedemption but class‑scoped.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param ClassId Id of the class the purchased item should be associated with
      @param SteamId Steam user id making the purchase
      @param Currency Currency code to use
      @param Language Language code to use
      @param CatalogItemId LootLocker catalog item id to purchase
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString BeginSteamPurchaseRedemptionForClass(const FString& ForPlayerWithUlid, const int ClassId, const FString& SteamId, const FString& Currency, const FString& Language, const FString& CatalogItemId, const FLootLockerBeginSteamPurchaseRedemptionDelegateBP& OnCompletedRequest);

    /**
      Query the status of a Steam purchase entitlement.
     
      Use to poll a pending purchase (awaiting approval) or inspect a completed one.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param EntitlementId Id of the entitlement to check
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString QuerySteamPurchaseRedemptionStatus(const FString& ForPlayerWithUlid, const FString& EntitlementId, const FLootLockerQuerySteamPurchaseRedemptionStatusDelegateBP& OnCompletedRequest);

    /**
      Finalize an Approved Steam purchase (redeem entitlement items).
     
      Steam entitlement must be in Approved state first.
     
      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param EntitlementId Id of the entitlement to finalize
      @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString FinalizeSteamPurchaseRedemption(const FString& ForPlayerWithUlid, const FString& EntitlementId, const FLootLockerDefaultResponseBP& OnCompletedRequest);

    /**
      Refund one or more entitlements by their IDs.

      Submits a refund request for the specified entitlement IDs. Assets will be removed from
      inventory where possible, currency will be credited back, and any currency rewards from the
      entitlement will be clawed back.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param EntitlementIds The IDs of the entitlements to refund
      @param OnCompletedRequest Delegate for handling the server response
      @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RefundByEntitlementIds(const FString& ForPlayerWithUlid, const TArray<FString>& EntitlementIds, const FLootLockerRefundByEntitlementIdsResponseDelegate& OnCompletedRequest);

    /**
      Create a Stripe Checkout session for a catalog item.

      This initiates a Stripe-hosted checkout flow. The response contains a <c>checkout_link</c> — open it in a browser or webview so the player can complete the payment on Stripe's hosted checkout page.
      The response also contains an <c>entitlement_id</c> which can be used to track the purchase progress via the entitlements endpoint.

      Stripe in-app purchases must be configured in the LootLocker dashboard for this to work.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param CatalogItemId The ULID of the catalog item to purchase
      @param OnCompletedRequest Delegate for handling the server response
      @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreateStripeCheckoutSession(const FString& ForPlayerWithUlid, const FString& CatalogItemId, const FLootLockerCreateStripeCheckoutSessionDelegateBP& OnCompletedRequest);

    /**
      Initiate an async purchase of a single catalog item using a specified wallet.
      The async purchase flow uses a dedicated endpoint and returns an entitlement_id to poll for status.
      Use the AsyncPollAsyncPurchase Blueprint node (or StartAsyncPurchasePolling in C++) for an automatic polling experience.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param WalletId The id of the wallet to use for the purchase
      @param ItemId The catalog listing id of the item to purchase
      @param Quantity The quantity to purchase
      @param OnCompletedRequest Delegate for handling the server response
      @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString InitiateAsyncPurchaseSingleCatalogItem(const FString& ForPlayerWithUlid, const FString& WalletId, const FString& ItemId, const int Quantity, const FLootLockerAsyncPurchaseInitiatedDelegateBP& OnCompletedRequest);

    /**
      Initiate an async purchase of one or more catalog items using a specified wallet.
      The async purchase flow uses a dedicated endpoint and returns an entitlement_id to poll for status.
      Use the AsyncPollAsyncPurchase Blueprint node (or StartAsyncPurchasePolling in C++) for an automatic polling experience.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param WalletId The id of the wallet to use for the purchase
      @param Items The catalog items with quantities to purchase
      @param OnCompletedRequest Delegate for handling the server response
      @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString InitiateAsyncPurchaseCatalogItems(const FString& ForPlayerWithUlid, const FString& WalletId, const TArray<FLootLockerCatalogItemAndQuantityPair>& Items, const FLootLockerAsyncPurchaseInitiatedDelegateBP& OnCompletedRequest);

    /**
      Get the current status of an async purchase.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param EntitlementId The entitlement id returned when initiating the async purchase
      @param OnCompletedRequest Delegate for handling the server response
      @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAsyncPurchaseStatus(const FString& ForPlayerWithUlid, const FString& EntitlementId, const FLootLockerAsyncPurchaseStatusDelegateBP& OnCompletedRequest);

    /**
      Retry a failed async purchase.

      @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
      @param EntitlementId The entitlement id of the failed purchase
      @param WalletId The id of the wallet to use for the retry
      @param Items The catalog items with quantities from the original purchase
      @param OnCompletedRequest Delegate for handling the server response
      @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString RetryAsyncPurchase(const FString& ForPlayerWithUlid, const FString& EntitlementId, const FString& WalletId, const TArray<FLootLockerCatalogItemAndQuantityPair>& Items, const FLootLockerAsyncPurchaseInitiatedDelegateBP& OnCompletedRequest);

    /**
      Cancel an ongoing async purchase polling process started via the AsyncPollAsyncPurchase Blueprint node.

      @param ProcessID The process id returned by StartAsyncPurchasePolling
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Purchases")
    static void CancelAsyncPurchasePolling(const FString& ProcessID);

    //==================================================
    // Triggers
    //==================================================

    /**
     Invoke triggers by their keys.

     Response lists:
     - succeeded: keys that executed successfully
     - failed: keys that failed and the reason

     The overall request may succeed even if some triggers fail; inspect both lists.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param KeysToInvoke Keys of the triggers to invoke
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Triggers", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString InvokeTriggersByKey(const FString& ForPlayerWithUlid, const TArray<FString>& KeysToInvoke, const FLootLockerInvokeTriggersByKeyResponseBP& OnComplete);

    //==================================================
    // Notifications
    //==================================================

    /**
     List notifications with default pagination (no filters).

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Notifications", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListNotificationsWithDefaultParameters(const FString& ForPlayerWithUlid, const FLootLockerListNotificationsResponseBP& OnComplete);

    /**
     List notifications with filters and pagination.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param ShowRead Include previously read notifications
     @param CustomNotificationsFilter Optional: Filter for custom, non custom, or all notifications
     @param OfType Optional: Filter by notification type (custom types must match ^[a-z_-]+\.[a-z_-]+\.[a-z_-]+$ )
     @param WithSource Optional: Filter by notification source
     @param PerPage Optional: Page size
     @param Page Optional: Page index (0 or 1 based depending on API convention)
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Notifications", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid = ""))
    static UPARAM(DisplayName = "RequestId") FString ListNotifications(const FString& ForPlayerWithUlid, bool ShowRead, const FString& OfType, const FString& WithSource, ELootLockerCustomNotificationFiltering CustomNotificationsFilter, int PerPage, int Page, const FLootLockerListNotificationsResponseBP& OnComplete);

    /**
     List notifications filtered by priority plus other filters.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param WithPriority Priority to filter by
     @param ShowRead Include previously read notifications
     @param CustomNotificationsFilter Optional: Filter for custom, non custom, or all notifications
     @param OfType Optional: Filter by notification type (pattern ^[a-z_-]+\.[a-z_-]+\.[a-z_-]+$ )
     @param WithSource Optional: Filter by source
     @param PerPage Optional: Page size
     @param Page Optional: Page index
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Notifications", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListNotificationsWithPriority(const FString& ForPlayerWithUlid, ELootLockerNotificationPriority WithPriority, bool ShowRead, const FString& OfType, const FString& WithSource, ELootLockerCustomNotificationFiltering CustomNotificationsFilter, int PerPage, int Page, const FLootLockerListNotificationsResponseBP& OnComplete);

  /*
   Parse notification body as String.

   @param Content Source notification content
   @param OutValue Parsed value if successful
   @return True if parsing succeeded
  */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsString(const FLootLockerNotificationContent& Content, FString& OutValue);

  /*
   Parse notification body as Float.

   @param Content Source notification content
   @param OutValue Parsed value if successful
   @return True if parsing succeeded
  */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsFloat(const FLootLockerNotificationContent& Content, float& OutValue);

    /*
     Parse notification body as Integer.

     @param Content Source notification content
     @param OutValue Parsed value if successful
     @return True if parsing succeeded
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsInteger(const FLootLockerNotificationContent& Content, int& OutValue);

    /*
     Parse notification body as Bool.

     @param Content Source notification content
     @param OutValue Parsed value if successful
     @return True if parsing succeeded
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsBool(const FLootLockerNotificationContent& Content, bool& OutValue);

    /*
     Parse notification body as Float Array.

     @param Content Source notification content
     @param OutValue Parsed values if successful
     @return True if parsing succeeded
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsFloatArray(const FLootLockerNotificationContent& Content, TArray<float>& OutValue);

    /*
     Parse notification body as Integer Array.

     @param Content Source notification content
     @param OutValue Parsed values if successful
     @return True if parsing succeeded
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsIntegerArray(const FLootLockerNotificationContent& Content, TArray<int>& OutValue);

    /*
     Parse notification body as Bool Array.

     @param Content Source notification content
     @param OutValue Parsed values if successful
     @return True if parsing succeeded
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsBoolArray(const FLootLockerNotificationContent& Content, TArray<bool>& OutValue);

    /*
     Parse notification body as Reward Notification structure.

     @param Content Source notification content
     @param OutValue Parsed value if successful
     @return True if parsing succeeded
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Notifications", meta = (ReturnDisplayName = "Success"))
    static bool TryGetContentBodyAsRewardNotification(const FLootLockerNotificationContent& Content, FLootLockerNotificationContentRewardBody& OutValue);


    /**
     Mark all unread notifications as read.

     Warning: This marks ALL unread notifications. If you have not paged through all notifications you may mark unseen ones as read.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Notifications", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString MarkAllNotificationsAsRead(const FString& ForPlayerWithUlid, const FLootLockerReadNotificationsResponseBP& OnComplete);

    /**
     Mark specific notifications (objects) as read if currently unread.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param Notifications Notification objects whose ids to mark as read
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Notifications", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString MarkNotificationsAsRead(const FString& ForPlayerWithUlid, const TArray<FLootLockerNotification>& Notifications, const FLootLockerReadNotificationsResponseBP& OnComplete);

    /**
     Mark notifications by id as read.

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param NotificationIDs Ids of notifications to mark as read
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Notifications", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString MarkNotificationsAsReadByIds(const FString& ForPlayerWithUlid, const TArray<FString>& NotificationIDs, const FLootLockerReadNotificationsResponseBP& OnComplete);

    /**
     Find notifications by identifying value (may return multiple).

    Identifying value mapping:
    - Trigger: trigger key
    - Google Play: product id
    - Apple App Store: transaction id
    - Steam Store: entitlement id
    - LootLocker virtual purchase: catalog item id
    - Twitch Drop: reward id
    - Custom notification: notification type (pattern ^[a-z0-9_-]+\.[a-z0-9_-]+\.[a-z0-9_-]+$ )

    @param NotificationsResponse Source response to search
    @param IdentifyingValue Identifying value to match
    @param Notifications Out array of found notifications (empty if none)
    @return True if one or more notifications found; false otherwise or if lookup table invalid
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Notifications", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static bool TryGetNotificationsByIdentifyingValue(const FLootLockerListNotificationsResponse& NotificationsResponse, const FString& IdentifyingValue, TArray<FLootLockerNotification>& Notifications);

    //==================================================
    // Broadcasts
    //==================================================

    /**
     List broadcast messages for this game with specified localisation and limit

     @param Languages Optional: Language codes to localize broadcasts
     @param Limit Optional: The count of items you want to retrieve.
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Broadcasts", meta = (AdvancedDisplay = "Languages,Limit,ForPlayerWithUlid", ForPlayerWithUlid = "", Limit = -1, AutoCreateRefTerm="Languages"))
    static UPARAM(DisplayName = "RequestId") FString ListBroadcasts(const TArray<FString>& Languages, int32 Limit, const FString& ForPlayerWithUlid, const FLootLockerListBroadcastsResponseBP& OnComplete);

    //==================================================
    // Messages
    //==================================================

    /**
     Get all messages for the player.

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param OnGetMessagesCompleted Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Messages", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetMessages(const FString& ForPlayerWithUlid, const FMessagesResponseDelegateBP& OnGetMessagesCompleted);

    //==================================================
    // Leaderboard
    //==================================================

    /**
     List leaderboards with their details.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param Count Optional: Number of leaderboards to retrieve
     @param After Optional: Cursor (id) after which to continue pagination
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = 50, After = 0, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListLeaderboards(const FString& ForPlayerWithUlid, int Count, int After, const FLootLockerListLeaderboardsResponseBP& OnCompletedRequestBP);

    /**
     Get rank for a single member on a leaderboard.

     If leaderboard is of type player the player object will also be included.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param LeaderboardKey Key of the leaderboard
     @param MemberId Member (player) id
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetMemberRank(const FString& ForPlayerWithUlid, FString LeaderboardKey, FString MemberId, const FLootLockerGetMemberRankResponseBP& OnCompletedRequestBP);

    /**
     Get all leaderboards plus this member's rank info where present.

     Includes player info for player-type leaderboards. Metadata included if enabled.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param MemberId Player id for player leaderboards or custom identifier for others
     @param Count Members per page
     @param After Pagination cursor (returned by previous call)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetAllMemberRanks(const FString& ForPlayerWithUlid, FString MemberId, const int Count, const int After, const FLootLockerGetAllMemberRanksResponseBP& OnCompletedRequestBP);

    /**
     Get ranks for a list of members on a leaderboard.

     Includes player objects for player-type leaderboards.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param Members Member ids to fetch
     @param LeaderboardKey Key of the leaderboard
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetByListOfMembers(const FString& ForPlayerWithUlid, TArray<FString> Members, FString LeaderboardKey, const FLootLockerGetByListOfMembersResponseBP& OnCompletedRequestBP);

    /**
     Get a page of leaderboard members.

     Maximum page size currently 2000. Includes player objects for player-type leaderboards.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param LeaderboardKey Key of the leaderboard
     @param Count Members per page
     @param After Pagination cursor (returned by previous call)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetScoreList(const FString& ForPlayerWithUlid, FString LeaderboardKey, int Count, int After, const FLootLockerGetScoreListResponseBP& OnCompletedRequestBP);

    /**
     Get the initial page of leaderboard members (no cursor yet).

     Maximum page size currently 2000. Includes player objects for player-type leaderboards.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param LeaderboardKey Key of the leaderboard
     @param Count Members per page
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetScoreListInitial(const FString& ForPlayerWithUlid, FString LeaderboardKey, int Count, const FLootLockerGetScoreListResponseBP& OnCompletedRequestBP);

    /**
     Submit a score for a member.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param MemberId Member (player) id
     @param LeaderboardKey Key of the leaderboard
     @param Score Score value to submit
     @param Metadata Optional: Metadata for the score (used if enabled on leaderboard)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SubmitScore(const FString& ForPlayerWithUlid, FString MemberId, FString LeaderboardKey, int Score, FString Metadata, const FLootLockerSubmitScoreResponseBP& OnCompletedRequestBP);
    /**
     Query what rank a score would achieve on a leaderboard (no submission).

     @param LeaderboardKey Key of the leaderboard
     @param Score Score value to evaluate
     @param OnCompletedRequestBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString QueryScore(const FString LeaderboardKey, const int Score, const FLootLockerSubmitScoreResponseBP & OnCompletedRequestBP, const FString& ForPlayerWithUlid = "");
    /**
     Increment an existing score by an amount (positive or negative).

     @param MemberId Optional: Custom member identifier (leave blank for player leaderboard to use player id)
     @param LeaderboardKey Key of the leaderboard
     @param Amount Amount to add (can be negative to subtract)
     @param OnCompletedRequestBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString IncrementScore(FString MemberId, const FString LeaderboardKey, const int Amount, const FLootLockerSubmitScoreResponseBP & OnCompletedRequestBP, const FString& ForPlayerWithUlid = "");
    /**
     List archive snapshots for a leaderboard.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param LeaderboardKey Key of the leaderboard whose archives to list
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListLeaderboardArchive(const FString& ForPlayerWithUlid, const FString& LeaderboardKey, const FLootLockerLeaderboardArchiveResponseBP& OnCompletedRequestBP);
    /**
     Get details for a specific leaderboard archive snapshot (ranks, scores, rewards).

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param Key Leaderboard key
     @param Count Optional: Number of items to retrieve (-1 uses server default)
     @param After Optional: Pagination cursor / id after which to continue
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetLeaderboardArchive(const FString& ForPlayerWithUlid, const FString& Key, int Count, const FString& After, const FLootLockerLeaderboardArchiveDetailResponseBP& OnCompletedRequestBP);

  /**
   Get leaderboard details including schedule and reward definitions.

   @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
   @param LeaderboardKey Key of the leaderboard
   @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
  */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Leaderboard", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetLeaderboardDetails(const FString& ForPlayerWithUlid, const FString& LeaderboardKey, const FLootLockerLeaderboardDetailsResponseBP& OnCompletedRequestBP);

    //==================================================
    // Drop Table
    //==================================================

  /**
   Compute and lock a drop table, producing its drops.

   Response lists assets locked; pick them later via the pick endpoint.

   @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
   @param TableId Drop table id
   @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
  */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | DropTable", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ComputeAndLockDropTable(const FString& ForPlayerWithUlid, int TableId, const FLootLockerComputeAndLockDropTableResponseBP& OnCompletedRequestBP);

    /**
     Pick one or more drops from a locked drop table.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param Picks Item ids to pick (empty for no picks)
     @param TableId Drop table id (must have been locked first)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | DropTable", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString PickDropsFromDropTable(const FString& ForPlayerWithUlid, TArray<int> Picks, int TableId, const FFLootLockerPickDropsFromDropTableResponseBP& OnCompletedRequestBP);

    //==================================================
    // Currencies
    //==================================================

    /**
     List available currencies for the game.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Currency", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListCurrencies(const FString& ForPlayerWithUlid, const FLootLockerListCurrenciesResponseBP& OnCompletedRequest);

    /**
     Get details about a currency.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param CurrencyCode Currency code
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Currency", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCurrencyDetails(const FString& ForPlayerWithUlid, const FString& CurrencyCode, const FLootLockerGetCurrencyDetailsResponseBP& OnCompletedRequest);

    /**
     List denominations for a currency.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param CurrencyCode Currency code to fetch denominations for
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Currency", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetCurrencyDenominationsByCode(const FString& ForPlayerWithUlid, const FString& CurrencyCode, const FLootLockerListDenominationsResponseBP& OnCompletedRequest);

    //==================================================
    // Platform Keys
    //==================================================

    /**
     List platform keys redeemed by the authenticated player.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param OnCompletedRequest Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Platform Keys", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListPlatformKeys(const FString& ForPlayerWithUlid, const FLootLockerListPlatformKeysResponseBP& OnCompletedRequest);

    //==================================================
    // Balances
    //==================================================

    /**
     List balances for a wallet

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param WalletID Wallet id
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Balance", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListBalancesInWallet(const FString& ForPlayerWithUlid, const FString& WalletID, const FLootLockerListBalancesForWalletResponseBP& OnComplete);

    /**
     Get information about a wallet

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param WalletID Wallet id
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Balance", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetWalletByWalletID(const FString& ForPlayerWithUlid, const FString& WalletID, const FLootLockerGetWalletResponseBP& OnComplete);

    /**
     Get a wallet for a specified holder

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param HolderULID Holder ulid
     @param HolderType Holder type
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Balance", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetWalletByHolderID(const FString& ForPlayerWithUlid, const FString& HolderULID, const ELootLockerWalletHolderTypes& HolderType, const FLootLockerGetWalletResponseBP& OnComplete);

    /**
     Credit (increase) the specified amount of the provided currency to the provided wallet

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param WalletID Unique ID of the wallet to credit the given amount of the given currency to
     @param CurrencyID Unique ID of the currency to credit
     @param Amount The amount of the given currency to credit to the given wallet
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Balance", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CreditBalanceToWallet(const FString& ForPlayerWithUlid, const FString& WalletID, const FString& CurrencyID, const FString& Amount, const FLootLockerCreditWalletResponseBP& OnComplete);

    /**
     Debit (decrease) the specified amount of the provided currency to the provided wallet

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
     @param WalletID Unique ID of the wallet to debit the given amount of the given currency from
     @param CurrencyID Unique ID of the currency to debit
     @param Amount The amount of the given currency to debit from the given wallet
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Balance", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DebitBalanceToWallet(const FString& ForPlayerWithUlid, const FString& WalletID, const FString& CurrencyID, const FString& Amount, const FLootLockerDebitWalletResponseBP& OnComplete);

    //==================================================
    // Catalogs
    //==================================================

    /**
     List the catalogs available for the game

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Catalog", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListCatalogs(const FString& ForPlayerWithUlid, const FLootLockerListCatalogsResponseBP& OnComplete);

    /**
     List the items in a catalog

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param CatalogKey Unique key of the catalog to list items from
    @param Count Optional: Number of items to retrieve. Use -1 to use the server default
    @param After Optional: Cursor for pagination. Use empty string to start from the beginning, or a cursor from a previous call for the next page
    @param OnComplete Delegate for handling the server response
    @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Catalog", meta = (DeprecatedFunction, DeprecationMessage="This method is deprecated, please use ListCatalogItemsV2 instead.", AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid="")) // Deprecation Date 2025-10-16
    static UPARAM(DisplayName = "RequestId") FString ListCatalogItems(const FString& ForPlayerWithUlid, const FString& CatalogKey, int Count, const FString& After, const FLootLockerListCatalogPricesResponseBP& OnComplete);

    /**
     List the items available in a specific catalog
     
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used.
     @param CatalogKey Unique Key of the catalog that you want to get items for
     @param PerPage Optional: Number of broadcasts per page
     @param Page Optional: Page number for pagination
     @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Catalog", meta = (AdvancedDisplay = "PerPage,Page,ForPlayerWithUlid", PerPage = -1, Page = -1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListCatalogItemsV2(const FString& ForPlayerWithUlid, const FString& CatalogKey, int PerPage, int Page, const FLootLockerListCatalogPricesV2ResponseBP& OnComplete);

    /**
     List catalog items by their catalog_listing_ids. Returns entries with entity details and optionally metadata inlined directly.
     @param CatalogListingIds Array of catalog_listing_id strings to look up (max 100)
     @param IncludeMetadata If true, includes metadata for each entry, filtered by MetadataKeys if provided
     @param MetadataKeys Optional: Specific metadata keys to include. Only applicable if IncludeMetadata is true. If empty, all metadata is returned.
     @param OnComplete Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute for the specified player ULID (default player if empty)
     @return A unique id for this request
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Catalog", meta = (AdvancedDisplay = "IncludeMetadata,MetadataKeys,ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListCatalogItemsById(const FString& ForPlayerWithUlid, const TArray<FString>& CatalogListingIds, bool IncludeMetadata, const TArray<FString>& MetadataKeys, const FLootLockerListCatalogItemsByIdResponseBP& OnComplete);

    /**
     Inline the data items from a catalog response into the catalog items
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Catalog")
    static TArray<FLootLockerInlinedCatalogEntry> ConvertCatalogToInlineItems(const FLootLockerListCatalogPricesResponse& Catalog);

    /**
     * Inline the "data items" from a catalog response into the catalog items themselves
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Catalog")
    static TArray<FLootLockerInlinedCatalogEntry> ConvertCatalogV2ToInlineItems(const FLootLockerListCatalogPricesV2Response& Catalog);

    //==================================================
    // Entitlements
    //==================================================

    /**
     List the player's historical entitlements

    Use this to retrieve entitlements the player has received regardless of origin (progression, purchases, leaderboard rewards, etc.)

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Count Optional: Number of entitlement records to retrieve. Use -1 to use the server default
    @param After Optional: Cursor for pagination. Use empty string to start from the beginning, or a cursor from a previous call for the next page
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Entitlements", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListEntitlements(const FString& ForPlayerWithUlid, int Count, const FString& After, const FLootLockerListEntitlementsResponseBP& OnComplete);

    /**
     List the player's historical entitlements, limited to entitlements that contain any of the given catalog listings

    Use this to retrieve entitlements the player has received regardless of origin (progression, purchases, leaderboard rewards, etc.)

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param CatalogListingIds Only return entitlements that contain an item belonging to any of these catalog listings. Leave empty to return entitlements regardless of catalog listing
    @param Count Optional: Number of entitlement records to retrieve. Use -1 to use the server default
    @param After Optional: Cursor for pagination. Use empty string to start from the beginning, or a cursor from a previous call for the next page
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Entitlements", meta = (AdvancedDisplay = "Count,After,ForPlayerWithUlid", Count = -1, After = "", ForPlayerWithUlid="", AutoCreateRefTerm = "CatalogListingIds"))
    static UPARAM(DisplayName = "RequestId") FString ListEntitlementsWithCatalogListingIds(const FString& ForPlayerWithUlid, const TArray<FString>& CatalogListingIds, int Count, const FString& After, const FLootLockerListEntitlementsResponseBP& OnComplete);

    /**
     Get details about a specific entitlement

    Use this to retrieve status and metadata for a given entitlement the player has received

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param EntitlementID Identifying ID of the entitlement to look up
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Entitlements", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetEntitlement(const FString& ForPlayerWithUlid, const FString& EntitlementID, const FLootLockerSingleEntitlementResponseBP& OnComplete);

    //==================================================
    // Feedback
    //==================================================

    /**
     List feedback categories for reporting or praising players

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Feedback", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListPlayerFeedbackCategories(const FString& ForPlayerWithUlid, const FLootLockerListFeedbackCategoryResponseBP& OnComplete);

    /**
     List feedback categories for reporting bugs or praising the game

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Feedback", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListGameFeedbackCategories(const FString& ForPlayerWithUlid, const FLootLockerListFeedbackCategoryResponseBP& OnComplete);

    /**
     List feedback categories for reporting or praising UGC content

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Feedback", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListUGCFeedbackCategories(const FString& ForPlayerWithUlid, const FLootLockerListFeedbackCategoryResponseBP& OnComplete);

    /**
     Send feedback about a player

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Ulid Ulid of the player the feedback concerns
    @param Description Text or reason for the feedback (e.g. "He is hacking", "Kind and helpful player")
    @param CategoryID Id of the feedback category (obtain via listing feedback categories)
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Feedback", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SendPlayerFeedback(const FString& ForPlayerWithUlid, const FString& Ulid, const FString& Description, const FString& CategoryID, const FLootLockerSendFeedbackResponseBP& OnComplete);

    /**
     Send feedback about the game

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Description Text or reason for the feedback (e.g. "Amazing game", "I found a bug in level 2")
    @param CategoryID Id of the feedback category (obtain via listing feedback categories)
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Feedback", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SendGameFeedback(const FString& ForPlayerWithUlid, const FString& Description, const FString& CategoryID, const FLootLockerSendFeedbackResponseBP& OnComplete);

    /**
     Send feedback about a UGC asset

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Ulid Ulid of the UGC asset the feedback concerns
    @param Description Text or reason for the feedback (e.g. "Amazing level", "Found collision issue near spawn")
    @param CategoryID Id of the feedback category (obtain via listing feedback categories)
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Feedback", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SendUGCFeedback(const FString& ForPlayerWithUlid, const FString& Ulid, const FString& Description, const FString& CategoryID, const FLootLockerSendFeedbackResponseBP& OnComplete);

    /**
     Send a report about a failed LootLocker request to be viewable in the LootLocker dashboard.

     This is intended for cases where a request fails and you want to report the details to LootLocker for debugging.
     It will not work for successful requests, unauthorized requests (HTTP 401), or throttled requests (HTTP 429).
     The request must have failed with a server response containing error details.
     Requires a feedback category named "lootlocker_request_failure" to exist in the game's feedback categories.

    @param UserDescription Optional description from the developer or player about the circumstances of the failure
    @param FailedResponse The response from the failed request to report
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Feedback")
    static UPARAM(DisplayName = "RequestId") FString SendLootLockerErrorReport(const FString& UserDescription, const FLootLockerResponse& FailedResponse, const FLootLockerSendFeedbackResponseBP& OnComplete);

    //==================================================
    // Metadata
    //==================================================

    /**
     List metadata for a source

    Retrieves a page of metadata entries for the specified source. If pagination values are not supplied the server defaults are used

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Source Source type to retrieve metadata for
    @param SourceID Id of the specific source (use "self" when Source is self)
    @param Page Optional: Page index (1-based). Use -1 to use the server default
    @param PerPage Optional: Items per page. Use -1 to use the server default
    @param IgnoreFiles Optional: Redact Base64 file entries to avoid downloading large payloads
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Page,PerPage,IgnoreFiles,ForPlayerWithUlid", Page = -1, PerPage = -1, IgnoreFiles = false, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListMetadata(const FString& ForPlayerWithUlid, const ELootLockerMetadataSources Source, const FString& SourceID, const int Page, const int PerPage, const bool IgnoreFiles, const FLootLockerListMetadataResponseBP& OnComplete);

    /**
     List metadata for a source filtered by tags

    Only entries containing all provided tags are returned

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Source Source type to retrieve metadata for
    @param SourceID Id of the specific source (use "self" when Source is self)
    @param Tags Tags all returned metadata entries must include
    @param Page Optional: Page index (1-based). Use -1 to use the server default
    @param PerPage Optional: Items per page. Use -1 to use the server default
    @param IgnoreFiles Optional: Redact Base64 file entries to avoid downloading large payloads
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Page,PerPage,Tags,IgnoreFiles,ForPlayerWithUlid", Page = -1, PerPage = -1, IgnoreFiles = false, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListMetadataWithTags(const FString& ForPlayerWithUlid, const ELootLockerMetadataSources Source, const FString& SourceID, const TArray<FString>& Tags, const int Page, const int PerPage, const bool IgnoreFiles, const FLootLockerListMetadataResponseBP& OnComplete);

    /**
     Get a metadata entry by key

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Source Source type to retrieve metadata for
    @param SourceID Id of the specific source (use "self" when Source is self)
    @param Key Metadata key to fetch
    @param IgnoreFiles Optional: Redact Base64 file entries to avoid downloading large payloads
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "IgnoreFiles,ForPlayerWithUlid", IgnoreFiles = false, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetMetadata(const FString& ForPlayerWithUlid, const ELootLockerMetadataSources Source, const FString& SourceID, const FString& Key, const bool IgnoreFiles, const FLootLockerGetMetadataResponseBP& OnComplete);

    /**
     Get metadata entries for multiple sources and keys

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param SourcesAndKeysToGet Source/key groups to retrieve
    @param IgnoreFiles Optional: Redact Base64 file entries to avoid downloading large payloads
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "IgnoreFiles,ForPlayerWithUlid", IgnoreFiles = false, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetMultisourceMetadata(const FString& ForPlayerWithUlid, const TArray<FLootLockerMetadataSourceAndKeys>& SourcesAndKeysToGet, const bool IgnoreFiles, const FLootLockerGetMultisourceMetadataResponseBP& OnComplete);

    /**
     Parse a metadata entry into typed values

    Convenience node that switches on the entry type and outputs the typed value pins. On failure the error pin is triggered and ErrorMessage populated

    @param Entry Entry to parse
    @param MetadataTypeSwitch Output execution pins for possible metadata types
    @param StringValue Parsed string value (valid if OnString executed)
    @param IntegerValue Parsed integer value (valid if OnInteger executed)
    @param FloatValue Parsed float value (valid if OnFloat executed)
    @param NumberString Parsed number string value (valid if OnNumber executed)
    @param BoolValue Parsed boolean value (valid if OnBool executed)
    @param JsonStringValue Parsed JSON string value (valid if OnJsonString executed)
    @param Base64Value Parsed Base64 value (valid if OnBase64 executed)
    @param ErrorMessage Error message if parsing failed (OnError executed)
    @param OutEntry Reference to the original entry that was parsed
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Metadata", meta = (ExpandEnumAsExecs = "MetadataTypeSwitch", AdvancedDisplay = "OutEntry"))
    static void ParseLootLockerMetadataEntry(const FLootLockerMetadataEntry& Entry,
        ELootLockerMetadataParserOutputTypes& MetadataTypeSwitch,
        FString& StringValue,
        int& IntegerValue,
        float& FloatValue,
        FString& NumberString,
        bool& BoolValue,
        FString& JsonStringValue,
        FLootLockerMetadataBase64Value& Base64Value,
        FString& ErrorMessage,
        FLootLockerMetadataEntry& OutEntry);

    /**
     Set metadata for a source

    Supply an array of metadata actions (create, update, delete). Some actions may fail independently; inspect errors in the response

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied, the default player will be used
    @param Source Source type to modify metadata for
    @param SourceID Id of the specific source
    @param MetadataToActionsToPerform Actions to perform in this set operation
    @param OnComplete Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SetMetadata(const FString& ForPlayerWithUlid, const ELootLockerMetadataSources Source, const FString& SourceID, const TArray<FLootLockerSetMetadataAction>& MetadataToActionsToPerform, const FLootLockerSetMetadataResponseBP& OnComplete);

    /**
     Construct a metadata action with a string value

    @param Action Action to perform (create/update/delete)
    @param Key Metadata key
    @param Value String value to set
    @param Tags Tags to apply
    @param Access Access flags (e.g. game_api.read, game_api.write)
    @return Metadata action usable with SetMetadata
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Tags,Access", AutoCreateRefTerm = "Tags,Access"))
    static FLootLockerSetMetadataAction MakeMetadataActionString(ELootLockerMetadataActions Action, const FString& Key, const FString& Value, const TArray<FString>& Tags, const TArray<FString>& Access);

    /**
     Construct a metadata action with a float value

    @param Action Action to perform (create/update/delete)
    @param Key Metadata key
    @param Value Float value to set
    @param Tags Tags to apply
    @param Access Access flags (e.g. game_api.read, game_api.write)
    @return Metadata action usable with SetMetadata
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Tags,Access", AutoCreateRefTerm = "Tags,Access"))
    static FLootLockerSetMetadataAction MakeMetadataActionFloat(ELootLockerMetadataActions Action, const FString& Key, const float& Value, const TArray<FString>& Tags, const TArray<FString>& Access);

    /**
     Construct a metadata action with an integer value

    @param Action Action to perform (create/update/delete)
    @param Key Metadata key
    @param Value Integer value to set
    @param Tags Tags to apply
    @param Access Access flags (e.g. game_api.read, game_api.write)
    @return Metadata action usable with SetMetadata
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Tags,Access", AutoCreateRefTerm = "Tags,Access"))
    static FLootLockerSetMetadataAction MakeMetadataActionInteger(ELootLockerMetadataActions Action, const FString& Key, const int Value, const TArray<FString>& Tags, const TArray<FString>& Access);

    /**
     Construct a metadata action with a bool value

    @param Action Action to perform (create/update/delete)
    @param Key Metadata key
    @param Value Boolean value to set
    @param Tags Tags to apply
    @param Access Access flags (e.g. game_api.read, game_api.write)
    @return Metadata action usable with SetMetadata
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Tags,Access", AutoCreateRefTerm = "Tags,Access"))
    static FLootLockerSetMetadataAction MakeMetadataActionBool(ELootLockerMetadataActions Action, const FString& Key, const bool Value, const TArray<FString>& Tags, const TArray<FString>& Access);

    /**
     Construct a metadata action with a JSON value

    @param Action Action to perform (create/update/delete)
    @param Key Metadata key
    @param Value JSON string (array or object) to set
    @param Tags Tags to apply
    @param Access Access flags (e.g. game_api.read, game_api.write)
    @param Succeeded Output: True if JSON parsed as array or object
    @param ConstructedEntry Output: Constructed metadata action
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Tags,Access", AutoCreateRefTerm = "Tags,Access"))
    static void MakeMetadataActionJson(ELootLockerMetadataActions Action, const FString& Key, const FString& Value, const TArray<FString>& Tags, const TArray<FString>& Access, bool& Succeeded, FLootLockerSetMetadataAction& ConstructedEntry);

    /**
     Construct a metadata action with a Base64 value

    @param Action Action to perform (create/update/delete)
    @param Key Metadata key
    @param Value Base64 value wrapper to set
    @param Tags Tags to apply
    @param Access Access flags (e.g. game_api.read, game_api.write)
    @return Metadata action usable with SetMetadata
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Metadata", meta = (AdvancedDisplay = "Tags,Access", AutoCreateRefTerm = "Tags,Access"))
    static FLootLockerSetMetadataAction MakeMetadataActionBase64(ELootLockerMetadataActions Action, const FString& Key, const FLootLockerMetadataBase64Value& Value, const TArray<FString>& Tags, const TArray<FString>& Access);
    
    //==================================================
    // Surveys
    //==================================================

    /**
     List the surveys the current player can see, filtered by each survey's segments.

     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Surveys", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListSurveys(const FLootLockerListSurveysResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Get a single survey and its questions, if the current player meets the survey's segments.

     @param SurveyId The ULID of the survey to fetch
     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Surveys", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetSurvey(const FString& SurveyId, const FLootLockerGetSurveyResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Record a completion of the given survey for the current player.

     Answers are submitted separately through the player metadata API using each question's metadata_key.
     The request fails when a required question has no stored answer.

     @param SurveyId The ULID of the survey to complete
     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Surveys", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CompleteSurvey(const FString& SurveyId, const FLootLockerCompleteSurveyResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Submit answers to a survey for the current player.

     Survey answers are stored as player metadata, so this writes each answer to the player's own metadata
     under the question's metadata_key. Call CompleteSurvey afterwards to record the completion.
     Build the answers with MakeSurveyTextAnswer and friends so the declared type matches the question.

     @param Answers The answers to submit
     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Surveys", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SubmitSurveyAnswers(const TArray<FLootLockerSurveyAnswer>& Answers, const FLootLockerSetMetadataResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Build a text answer for a short_text, long_text, date or select question.

     @param MetadataKey The question's metadata_key
     @param Value The answer text
     @return The answer, ready for SubmitSurveyAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Surveys")
    static FLootLockerSurveyAnswer MakeSurveyTextAnswer(const FString& MetadataKey, const FString& Value);

    /**
     Build a number answer for a number question.

     @param MetadataKey The question's metadata_key
     @param Value The answer number
     @return The answer, ready for SubmitSurveyAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Surveys")
    static FLootLockerSurveyAnswer MakeSurveyNumberAnswer(const FString& MetadataKey, float Value);

    /**
     Build a bool answer for a checkbox question.

     @param MetadataKey The question's metadata_key
     @param Value The answer value
     @return The answer, ready for SubmitSurveyAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Surveys")
    static FLootLockerSurveyAnswer MakeSurveyBoolAnswer(const FString& MetadataKey, bool Value);

    /**
     Build a multi-select answer for a multiselect question.

     @param MetadataKey The question's metadata_key
     @param SelectedValues The selected option values
     @return The answer, ready for SubmitSurveyAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Surveys", meta = (AutoCreateRefTerm = "SelectedValues"))
    static FLootLockerSurveyAnswer MakeSurveyMultiSelectAnswer(const FString& MetadataKey, const TArray<FString>& SelectedValues);

    //==================================================
    // Followers
    //==================================================

    /**
     List followers for a specific player

     Cursor-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerPublicUid Public UID whose follower list to retrieve
     @param Cursor Optional: Pagination cursor (empty for the first page)
     @param Count Optional: Items per page (-1 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Followers", meta = (AdvancedDisplay = "Cursor,Count,ForPlayerWithUlid", Cursor="", Count=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFollowersForPlayer(const FString& ForPlayerWithUlid, const FString& PlayerPublicUid, const FString& Cursor, int32 Count, const FLootLockerListFollowersResponseBP& OnResponseCompletedBP);

    /**
     List followers for the requesting player

     Cursor-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Cursor Optional: Pagination cursor (empty for the first page)
     @param Count Optional: Items per page (-1 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Followers", meta = (AdvancedDisplay = "Cursor,Count,ForPlayerWithUlid", Cursor="", Count=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFollowers(const FString& ForPlayerWithUlid, const FString& Cursor, int32 Count, const FLootLockerListFollowersResponseBP& OnResponseCompletedBP);

    /**
     List players a specific player is following

     Cursor-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerPublicUid Public UID whose following list to fetch
     @param Cursor Optional: Pagination cursor (empty for the first page)
     @param Count Optional: Items per page (-1 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Followers", meta = (AdvancedDisplay = "Cursor,Count,ForPlayerWithUlid", Cursor="", Count=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFollowingForPlayer(const FString& ForPlayerWithUlid, const FString& PlayerPublicUid, const FString& Cursor, int32 Count, const FLootLockerListFollowersResponseBP& OnResponseCompletedBP);

    /**
     List players the requesting player is following

     Cursor-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Cursor Optional: Pagination cursor (empty for the first page)
     @param Count Optional: Items per page (-1 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Followers", meta = (AdvancedDisplay = "Cursor,Count,ForPlayerWithUlid", Cursor="", Count=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFollowing(const FString& ForPlayerWithUlid, const FString& Cursor, int32 Count, const FLootLockerListFollowersResponseBP& OnResponseCompletedBP);

    /**
     Follow a player

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerPublicUid Public UID to follow
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Followers", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString FollowPlayer(const FString& ForPlayerWithUlid, const FString& PlayerPublicUid, const FLootLockerFollowActionResponseBP& OnResponseCompletedBP);
    
    /**
     Unfollow a player

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerPublicUid Public UID to unfollow
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Followers", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UnfollowPlayer(const FString& ForPlayerWithUlid, const FString& PlayerPublicUid, const FLootLockerFollowActionResponseBP& OnResponseCompletedBP);

    //==================================================
    // Friends
    //==================================================

    /**
     List friends for the requesting player

     Page-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Page Optional: 1-based page index (<=0 uses server default)
     @param PerPage Optional: Items per page (<=0 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "Page,PerPage,ForPlayerWithUlid", Page=-1, PerPage=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFriends(const FString& ForPlayerWithUlid,  int32 Page, int32 PerPage, const FLootLockerListFriendsResponseBP& OnResponseCompletedBP);

    /**
     List friends on the specified platform for the requesting player

     Page-based pagination supported

     @param Platform Platform to filter friends by
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Page Optional: 1-based page index (<=0 uses server default)
     @param PerPage Optional: Items per page (<=0 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "Page,PerPage,ForPlayerWithUlid", Page=-1, PerPage=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListFriendsByPlatform(ELootLockerPlatform Platform, const FString& ForPlayerWithUlid, int32 Page, int32 PerPage, const FLootLockerListFriendsResponseBP& OnResponseCompletedBP);

    /**
     List incoming friend requests for the requesting player

     Page-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Page Optional: 1-based page index (<=0 uses server default)
     @param PerPage Optional: Items per page (<=0 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "Page,PerPage,ForPlayerWithUlid", Page=-1, PerPage=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListIncomingFriendRequests(const FString& ForPlayerWithUlid, int32 Page, int32 PerPage, const FLootLockerListIncomingFriendRequestsResponseBP& OnResponseCompletedBP);

    /**
     List outgoing friend requests created by the requesting player

     Page-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Page Optional: 1-based page index (<=0 uses server default)
     @param PerPage Optional: Items per page (<=0 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "Page,PerPage,ForPlayerWithUlid", Page=-1, PerPage=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListOutgoingFriendRequests(const FString& ForPlayerWithUlid, int32 Page, int32 PerPage, const FLootLockerListOutgoingFriendRequestsResponseBP& OnResponseCompletedBP);
    
    /**
     Send a friend request to a player

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerULID Target player ULID
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SendFriendRequest(const FString& ForPlayerWithUlid, const FString& PlayerULID, const FLootLockerFriendActionResponseBP& OnResponseCompletedBP);
    
    /**
     Remove a friend from the requesting player's friend list

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerULID Friend ULID to remove
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeleteFriend(const FString& ForPlayerWithUlid, const FString& PlayerULID, const FLootLockerFriendActionResponseBP& OnResponseCompletedBP);
    
    /**
     Cancel an outgoing friend request

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerULID Player ULID whose pending request to cancel
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CancelOutgoingFriendRequest(const FString& ForPlayerWithUlid, const FString& PlayerULID, const FLootLockerFriendActionResponseBP& OnResponseCompletedBP);
    
    /**
     Accept an incoming friend request

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerULID Player ULID whose request to accept
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString AcceptIncomingFriendRequest(const FString& ForPlayerWithUlid, const FString& PlayerULID, const FLootLockerFriendActionResponseBP& OnResponseCompletedBP);
    
    /**
     Decline an incoming friend request

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerULID Player ULID whose request to decline
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString DeclineIncomingFriendRequest(const FString& ForPlayerWithUlid, const FString& PlayerULID, const FLootLockerFriendActionResponseBP& OnResponseCompletedBP);
    
    /**
     List blocked players for the requesting player

     Page-based pagination supported

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Page Optional: 1-based page index (<=0 uses server default)
     @param PerPage Optional: Items per page (<=0 uses server default)
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "Page,PerPage,ForPlayerWithUlid", Page=-1, PerPage=-1, ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString ListBlockedPlayers(const FString& ForPlayerWithUlid, int32 Page, int32 PerPage, const FLootLockerListBlockedPlayersResponseBP& OnResponseCompletedBP);
    
    /**
     Retrieve details for a specific friend

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param FriendUlid Friend ULID whose info to retrieve
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetFriend(const FString& ForPlayerWithUlid, const FString& FriendUlid, const FLootLockerGetFriendResponseBP& OnResponseCompletedBP);
    
    /**
     Block a player

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerULID Player ULID to block
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString BlockPlayer(const FString& ForPlayerWithUlid, const FString& PlayerULID, const FLootLockerFriendActionResponseBP& OnResponseCompletedBP);
    
    /**
     Unblock a player

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerULID Player ULID to unblock
     @param OnResponseCompletedBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Friends", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UnblockPlayer(const FString& ForPlayerWithUlid, const FString& PlayerULID, const FLootLockerFriendActionResponseBP& OnResponseCompletedBP);

    //==================================================
    // Referrals
    //==================================================

    /**
     Get the calling player's referral code and their rewarded-referral count against each active
     program's cap. Use this to render an invite-a-friend screen.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Referrals", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetReferralInvite(const FString& ForPlayerWithUlid, const FLootLockerReferralInviteResponseBP& OnCompletedRequestBP);

    /**
     List the calling player's own referrals, newest first, including ones still pending their qualifying
     action.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Page Optional: 1-based page of referrals (server default when 0)
     @param PerPage Optional: Number of referrals per page, 1-200 (server default when 0)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Referrals", meta = (AdvancedDisplay = "ForPlayerWithUlid,Page,PerPage", ForPlayerWithUlid="", Page="1", PerPage="10"))
    static UPARAM(DisplayName = "RequestId") FString ListMyReferrals(const FString& ForPlayerWithUlid, int Page, int PerPage, const FLootLockerReferralListResponseBP& OnCompletedRequestBP);

    //==================================================
    // Equipment
    //==================================================

    /**
     Get the calling player's loadout: every equipment slot the game defines for the player entity, each
     with the stack attached to it.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Page Optional: 1-based page of equipment groups (server default when 0)
     @param PerPage Optional: Number of equipment groups per page (server default when 0)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Equipment", meta = (AdvancedDisplay = "ForPlayerWithUlid,Page,PerPage", ForPlayerWithUlid="", Page="1", PerPage="10"))
    static UPARAM(DisplayName = "RequestId") FString GetEquipmentLoadout(const FString& ForPlayerWithUlid, int Page, int PerPage, const FLootLockerEquipmentLoadoutResponseBP& OnCompletedRequestBP);

    /**
     Get the loadout attached to one entity. Only the "player" entity type is supported, and a player may
     only read their own entity.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param EntityType The entity type to read the loadout for. Only "player" is supported
     @param SourceId The ULID of the entity. For the "player" entity type this is the player ULID
     @param Page Optional: 1-based page of equipment groups (server default when 0)
     @param PerPage Optional: Number of equipment groups per page (server default when 0)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Equipment", meta = (AdvancedDisplay = "ForPlayerWithUlid,Page,PerPage", ForPlayerWithUlid="", Page="1", PerPage="10"))
    static UPARAM(DisplayName = "RequestId") FString GetEntityEquipmentLoadout(const FString& ForPlayerWithUlid, const FString& EntityType, const FString& SourceId, int Page, int PerPage, const FLootLockerEquipmentLoadoutResponseBP& OnCompletedRequestBP);

    /**
     Get another player's loadout by their public UID, addressed within the caller's game.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param PlayerPublicUid The public UID of the player whose loadout to read
     @param Page Optional: 1-based page of equipment groups (server default when 0)
     @param PerPage Optional: Number of equipment groups per page (server default when 0)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Equipment", meta = (AdvancedDisplay = "ForPlayerWithUlid,Page,PerPage", ForPlayerWithUlid="", Page="1", PerPage="10"))
    static UPARAM(DisplayName = "RequestId") FString GetOtherPlayersEquipmentLoadout(const FString& ForPlayerWithUlid, const FString& PlayerPublicUid, int Page, int PerPage, const FLootLockerEquipmentLoadoutResponseBP& OnCompletedRequestBP);

    /**
     List the calling player's unequipped inventory stacks that a slot would accept.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param SlotId The ULID of the equipment slot to list candidates for
     @param Page Optional: 1-based page of candidates (server default when 0)
     @param PerPage Optional: Number of candidates per page (server default when 0)
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Equipment", meta = (AdvancedDisplay = "ForPlayerWithUlid,Page,PerPage", ForPlayerWithUlid="", Page="1", PerPage="10"))
    static UPARAM(DisplayName = "RequestId") FString ListEquipmentSlotCandidates(const FString& ForPlayerWithUlid, const FString& SlotId, int Page, int PerPage, const FLootLockerEquipmentSlotCandidatesResponseBP& OnCompletedRequestBP);

    /**
     Equip an inventory stack into an equipment slot. Equipping more than the slot accepts splits the stack,
     leaving the remainder in the inventory.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Request The equip request
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Equipment", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString EquipStack(const FString& ForPlayerWithUlid, const FLootLockerEquipmentEquipRequest& Request, const FLootLockerEquipmentEquipResponseBP& OnCompletedRequestBP);

    /**
     Detach an equipment entry, returning its stack to the inventory.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param EntryId The equipment entry ULID
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Equipment", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UnequipStack(const FString& ForPlayerWithUlid, const FString& EntryId, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    //==================================================
    // Identity
    //==================================================

    /**
     Get the identity the current session is linked to, including the publisher it belongs to, the provider
     credentials linked to it and, when populated, the games it has been active in.

     The Providers list carries the credential ids that UnlinkProvider takes. Each entry's Provider_type is
     resolved from its Provider slug, and is Unknown for a slug this SDK does not map.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Identity", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetIdentity(const FString& ForPlayerWithUlid, const FLootLockerIdentityResponseBP& OnCompletedRequestBP);

    /**
     Look up identities by id and/or by the games they have been active in. At least one of the two filters
     must be supplied.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Request The lookup request
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Identity", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString LookupIdentities(const FString& ForPlayerWithUlid, const FLootLockerIdentityLookupRequest& Request, const FLootLockerIdentityLookupResponseBP& OnCompletedRequestBP);

    /**
     Record a provider credential against the identity of the current session. A 409 means the credential
     belongs to another identity; the merge offer is then on the response's Conflict field.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Request The link request
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Identity", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString LinkProvider(const FString& ForPlayerWithUlid, const FLootLockerIdentityLinkRequest& Request, const FLootLockerIdentityLinkResponseBP& OnCompletedRequestBP);

    /**
     Remove a provider credential from the current identity. The last remaining credential cannot be removed
     and is answered with 422.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param CredentialId The ULID of the credential to remove
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Identity", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString UnlinkProvider(const FString& ForPlayerWithUlid, const FString& CredentialId, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     See what merging another identity into the current one would resolve, without executing anything.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param MergeIdentityId The ULID of the identity to merge into the authenticated identity
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Identity", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString PreviewIdentityMerge(const FString& ForPlayerWithUlid, const FString& MergeIdentityId, const FLootLockerIdentityMergePreviewResponseBP& OnCompletedRequestBP);

    /**
     Merge another identity into the current one, keeping the current identity. Destructive: every game in
     which both identities have a live player must carry a resolution naming the player to keep.

     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @param Request The merge request
     @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Identity", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString MergeIdentities(const FString& ForPlayerWithUlid, const FLootLockerIdentityMergeRequest& Request, const FLootLockerIdentityMergeResponseBP& OnCompletedRequestBP);

    //==================================================
    // Miscellaneous
    //==================================================

    /**
     Get current server time

    Can also be used as a lightweight ping

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Miscellaneous", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetServerTime(const FString& ForPlayerWithUlid, const FTimeResponseDelegateBP& OnCompletedRequestBP);

    /**
     Get the human readable name of the platform the player last signed in with, for display only.

     The value comes from a fixed table, so it is identical in the editor and in a packaged build.
     It is not localised. Use GetLastActivePlatformIdentifier when you need a stable value to store,
     compare or report.

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
    @return Display name of the last active platform (empty if unknown)
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Miscellaneous", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "Platform") FString GetLastActivePlatform(const FString& ForPlayerWithUlid);

    /**
     Get the canonical identifier of the platform the player last signed in with.

     This is the value the LootLocker API uses (for example "google_play_games"), and it is stable
     across editor and packaged builds. Prefer this over GetLastActivePlatform for anything that is
     stored, compared or reported.

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
    @return Platform identifier of the last active platform (empty if unknown)
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Miscellaneous", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "PlatformIdentifier") FString GetLastActivePlatformIdentifier(const FString& ForPlayerWithUlid);

    /**
     Get meta information about the game

    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Miscellaneous")
    static UPARAM(DisplayName = "RequestId") FString GetGameInfo(const FGameInfoResponseDelegateBP& OnCompletedRequestBP);

    //==================================================
    /// @addtogroup PublisherAccount
    /// @{

    /**
     Register a publisher account for the publisher that owns the configured game

    @param Email The account email address
    @param Password The account password. 8 to 72 bytes
    @param Scope Optional: The login to sign up through. Leave unset for the publisher login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountSignUp(const FString& Email, const FString& Password, const FLootLockerPublisherAccountScope& Scope, const FLootLockerPublisherAccountSignUpResponseDelegateBP& OnCompletedRequestBP);

    /**
     Register a publisher account through the publisher login

    @param Email The account email address
    @param Password The account password. 8 to 72 bytes
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountSignUpWithPublisherLogin(const FString& Email, const FString& Password, const FLootLockerPublisherAccountSignUpResponseDelegateBP& OnCompletedRequestBP);

    /**
     Log in to a publisher account and receive a publisher session

    @param Email The account email address
    @param Password The account password
    @param Scope Optional: The login to sign in through. Leave unset for the publisher login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountLogin(const FString& Email, const FString& Password, const FLootLockerPublisherAccountScope& Scope, const FLootLockerPublisherAccountSessionResponseDelegateBP& OnCompletedRequestBP);

    /**
     Log in to a publisher account through the publisher login and receive a publisher session

    @param Email The account email address
    @param Password The account password
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountLoginWithPublisherLogin(const FString& Email, const FString& Password, const FLootLockerPublisherAccountSessionResponseDelegateBP& OnCompletedRequestBP);

    /**
     Log in to a publisher account and start a game session in the configured game

    @param Email The account email address
    @param Password The account password
    @param Scope Optional: The login to sign in through. Leave unset for the publisher login
    @param OnLoginCompletedRequestBP Delegate for handling the publisher session response
    @param OnSessionCompletedRequestBP Delegate for handling the game session response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountLoginAndStartSession(const FString& Email, const FString& Password, const FLootLockerPublisherAccountScope& Scope, const FLootLockerPublisherAccountSessionResponseDelegateBP& OnLoginCompletedRequestBP, const FLootLockerPublisherAccountExchangeSessionResponseDelegateBP& OnSessionCompletedRequestBP);

    /**
     Exchange a publisher session for a game session in the configured game

    @param PublisherToken The publisher session token from login
    @param GameVersion Optional: The game version to record on the player session. Must be numeric dot-separated
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountExchangeSession(const FString& PublisherToken, const FString& GameVersion, const FLootLockerPublisherAccountExchangeSessionResponseDelegateBP& OnCompletedRequestBP);

    /**
     Mail a verification link to a publisher account

    @param Email The account email address
    @param Scope Optional: The login the account belongs to. Leave unset for the publisher login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountRequestVerification(const FString& Email, const FLootLockerPublisherAccountScope& Scope, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     Spend the token from a verification link

    @param Token The single-use token from the emailed link
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountConfirmVerification(const FString& Token, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     Mail a password reset link to a publisher account

    @param Email The account email address
    @param Scope Optional: The login the account belongs to. Leave unset for the publisher login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountRequestPasswordReset(const FString& Email, const FLootLockerPublisherAccountScope& Scope, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     Spend the token from a password reset link and replace the password

    @param Token The single-use token from the emailed link
    @param Password The new password. 8 to 72 bytes
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountConfirmPasswordReset(const FString& Token, const FString& Password, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     Mail a sign-in link, creating the account when the mailbox has none

    @param Email The account email address
    @param Scope Optional: The login to sign in through. Leave unset for the publisher login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountRequestMagicLink(const FString& Email, const FLootLockerPublisherAccountScope& Scope, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     Spend the token from a magic link and receive a publisher session

    @param Token The single-use token from the emailed link
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountConfirmMagicLink(const FString& Token, const FLootLockerPublisherAccountSessionResponseDelegateBP& OnCompletedRequestBP);

    /**
     Revoke a publisher session and every game session it minted

    @param PublisherToken The publisher session token from login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountRevokeSession(const FString& PublisherToken, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     List the caller's live publisher sessions

    @param PublisherToken The publisher session token from login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountListSessions(const FString& PublisherToken, const FLootLockerPublisherAccountListSessionsResponseDelegateBP& OnCompletedRequestBP);

    /**
     Delete the account that owns the publisher session

    @param PublisherToken The publisher session token from login
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountDeleteAccount(const FString& PublisherToken, const FLootLockerDefaultResponseBP& OnCompletedRequestBP);

    /**
     Complete a remote-login lease with a signed-in publisher session

    @param LeaseCode The lease code the redirect URL carried
    @param PublisherToken The publisher session token from login
    @param Nonce Optional: The lease's nonce, as a cross-check
    @param OnCompletedRequestBP Delegate for handling the server response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Publisher Account")
    static UPARAM(DisplayName = "RequestId") FString PublisherAccountCompleteLease(const FString& LeaseCode, const FString& PublisherToken, const FString& Nonce, const FLootLockerPublisherAccountCompleteLeaseResponseDelegateBP& OnCompletedRequestBP);

    /// @}

    /**
     Check the current connection and session state for a player.

     Performs fast local checks first, then a lightweight ping to the LootLocker servers.
     Returns one of the following states:
     - NotInitialized      — the SDK has not been configured (game API key is not set).
     - NotSignedIn         — no saved credentials exist for the specified player.
     - SavedButInactive    — the player has saved credentials but is not currently active in the
                             multi-player session. Call SetPlayerUlidToActive or start a new session first.
     - NoConnection        — the server could not be reached (no network, timeout, or status 0).
     - SignedInAndConnected — the session is valid and the server is reachable.
     - SessionExpired      — a session exists but the token is no longer valid (401 or non-ban 403).
     - Banned              — the player is currently banned; BanDetails is populated.
     - ServerError         — the server returned a 5xx or other unexpected error.

     Note: if automatic token refresh is enabled in the SDK config (AllowTokenRefresh), the underlying
     HTTP client may attempt a refresh when the ping returns 401 or 403. This method reports the
     resulting state after any such automatic behavior — it does not explicitly request a refresh.

    @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
    @param OnCompletedRequestBP Delegate for handling the response
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Miscellaneous", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CheckConnectionStatus(const FString& ForPlayerWithUlid, const FLootLockerConnectionStateResponseBP& OnCompletedRequestBP);

    //==================================================
    // Playtests
    //==================================================

    /**
     Get the calling player's onboarding progress for an active playtest: whether they completed it,
     the documents they acknowledged, and the answers stored to player metadata.

     @param Subdomain The playtest's public subdomain
     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Playtests", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString GetPlaytestOnboardingStatus(const FString& Subdomain, const FLootLockerPlaytestOnboardingStatusResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Complete onboarding for the calling player.

     Answers are submitted separately through the player metadata API using each question's
     metadata_key. The request fails when a required answer is missing or a required document is
     not acknowledged at its current content hash.

     @param Subdomain The playtest's public subdomain
     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Playtests", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString CompletePlaytestOnboarding(const FString& Subdomain, const FLootLockerCompletePlaytestOnboardingResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Record that the calling player acknowledged a playtest document at its current content hash.

     When the document has statements, send every statement id. Leave the request's statement_ids
     empty for documents without statements, where the body is optional.

     @param Subdomain The playtest's public subdomain
     @param DocumentId The ULID of the document to acknowledge
     @param Request The acknowledge request. See FLootLockerAcknowledgePlaytestDocumentRequest.
     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Playtests", meta = (AdvancedDisplay = "ForPlayerWithUlid,Request", ForPlayerWithUlid="", AutoCreateRefTerm = "Request"))
    static UPARAM(DisplayName = "RequestId") FString AcknowledgePlaytestDocument(const FString& Subdomain, const FString& DocumentId, const FLootLockerAcknowledgePlaytestDocumentRequest& Request, const FLootLockerAcknowledgePlaytestDocumentResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Submit answers to a playtest for the current player.

     Playtest answers are stored as player metadata, so this writes each answer to the player's own metadata
     under the question's metadata_key. Call CompletePlaytestOnboarding afterwards to record the completion.
     Build the answers with MakePlaytestTextAnswer and friends so the declared type matches the question.

     @param Answers The answers to submit
     @param OnCompleteBP Delegate for handling the server response
     @param ForPlayerWithUlid Optional: Execute the request for the player with the specified ulid. If not supplied the default player is used
     @return A unique id for this request, use this to match callbacks to requests when you have multiple simultaneous requests outbound
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Playtests", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static UPARAM(DisplayName = "RequestId") FString SubmitPlaytestAnswers(const TArray<FLootLockerPlaytestAnswerSubmission>& Answers, const FLootLockerSetMetadataResponseBP& OnCompleteBP, const FString& ForPlayerWithUlid);

    /**
     Build a text answer for a short_text, long_text, date or select playtest question.

     @param MetadataKey The question's metadata_key
     @param Value The answer text
     @return The answer, ready for SubmitPlaytestAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Playtests")
    static FLootLockerPlaytestAnswerSubmission MakePlaytestTextAnswer(const FString& MetadataKey, const FString& Value);

    /**
     Build a number answer for a number playtest question.

     @param MetadataKey The question's metadata_key
     @param Value The answer number
     @return The answer, ready for SubmitPlaytestAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Playtests")
    static FLootLockerPlaytestAnswerSubmission MakePlaytestNumberAnswer(const FString& MetadataKey, float Value);

    /**
     Build a bool answer for a checkbox playtest question.

     @param MetadataKey The question's metadata_key
     @param Value The answer value
     @return The answer, ready for SubmitPlaytestAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Playtests")
    static FLootLockerPlaytestAnswerSubmission MakePlaytestBoolAnswer(const FString& MetadataKey, bool Value);

    /**
     Build a multi-select answer for a multiselect playtest question.

     @param MetadataKey The question's metadata_key
     @param SelectedValues The selected option values
     @return The answer, ready for SubmitPlaytestAnswers
    */
    UFUNCTION(BlueprintPure, Category = "LootLocker Methods | Playtests", meta = (AutoCreateRefTerm = "SelectedValues"))
    static FLootLockerPlaytestAnswerSubmission MakePlaytestMultiSelectAnswer(const FString& MetadataKey, const TArray<FString>& SelectedValues);

    //==================================================
    // Presence
    //==================================================

    /**
     Force start the Presence WebSocket connection manually.
     This will override the automatic presence management and manually establish a connection.
     Use this when you need precise control over presence connections, otherwise let the SDK auto-manage.
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param OnCompleted Callback indicating whether the connection and authentication succeeded
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used.
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static void ForceStartPresenceConnection(const FLootLockerPresenceResponseBP& OnCompleted, const FString& ForPlayerWithUlid);

    /**
     Force stop the Presence WebSocket connection manually.
     This will override the automatic presence management and manually disconnect.
     Use this when you need precise control over presence connections, otherwise let the SDK auto-manage.
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param OnCompleted Optional callback indicating whether the disconnection succeeded
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used.
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static void ForceStopPresenceConnection(const FLootLockerPresenceResponseBP& OnCompleted, const FString& ForPlayerWithUlid);

    /**
     Force stop all Presence WebSocket connections manually.
     This will override the automatic presence management and disconnect all active connections.
     Use this when you need to immediately disconnect all presence connections.
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static void ForceStopAllPresenceConnections();

    /**
     Get a list of player ULIDs that currently have active Presence connections
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param OnCompleted Callback with array of player ULIDs that have active presence connections
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static TArray<FString> ListPresenceConnections();

    /**
     Update the player's presence status
     
     NOTE: To use this the rich presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param Status The status to set (e.g., "online", "in_game", "away")
     @param Metadata Optional metadata to include with the status
     @param OnCompleted Callback for the result of the operation
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used.
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static void UpdatePresenceStatus(const FString& Status, const TMap<FString, FString>& Metadata, const FLootLockerPresenceResponseBP& OnCompleted, const FString& ForPlayerWithUlid);

    /**
     Get the current Presence connection state for a specific player
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param OnCompleted Callback with the current connection state
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used.
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static ELootLockerPresenceConnectionState GetPresenceConnectionState(const FString& ForPlayerWithUlid);

    /**
     Check if Presence is connected and authenticated for a specific player
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used.
     @return True if connected and active, false otherwise
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static bool IsPresenceConnected(const FString& ForPlayerWithUlid);

    /**
     Get statistics about the Presence connection for a specific player
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param OnCompleted Callback with connection statistics
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used.
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static FLootLockerPresenceConnectionStats GetPresenceConnectionStats(const FString& ForPlayerWithUlid);

    /**
     Get the last status that was sent for a specific player
     
     NOTE: To use this the rich presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param OnCompleted Callback with the last sent status string
     @param ForPlayerWithUlid Optional: Execute the request for the specified player. If not supplied, the default player will be used.
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence", meta = (AdvancedDisplay = "ForPlayerWithUlid", ForPlayerWithUlid=""))
    static FString GetCurrentPresenceStatus(const FString& ForPlayerWithUlid);

    /**
     Enable or disable the entire Presence system
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param bEnabled Whether to enable presence
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static void SetPresenceEnabled(bool bEnabled);

    /**
     Check if presence system is currently enabled
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @return True if enabled, false otherwise
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static bool IsPresenceEnabled();

    /**
     Enable or disable automatic presence connection when sessions start
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param bEnabled Whether to auto-connect presence
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static void SetPresenceAutoConnectEnabled(bool bEnabled);

    /**
     Check if automatic presence connections are enabled
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @return True if auto-connect is enabled, false otherwise
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static bool IsPresenceAutoConnectEnabled();

    /**
     Enable or disable automatic presence disconnection when the application loses focus or is paused.
     When enabled, presence connections will automatically disconnect when the app goes to background
     and reconnect when it returns to foreground. Useful for saving battery on mobile or managing resources.
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @param bEnabled True to enable auto-disconnect on focus change, false to disable
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static void SetPresenceAutoDisconnectOnFocusChangeEnabled(bool bEnabled);

    /**
     Check if automatic presence disconnection on focus change is enabled
     
     NOTE: To use this the presence feature must be enabled for your game. Contact LootLocker support if you need assistance.
     
     @return True if auto-disconnect on focus change is enabled, false otherwise
     */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Presence")
    static bool IsPresenceAutoDisconnectOnFocusChangeEnabled();

    //==================================================
    // Utilities | Timezones
    //==================================================
    /**
     Get the player's current local IANA timezone as reported by the operating system.
     Prefer this over GetCurrentUTCOffsetAsIanaTimezone, since OS-reported timezones
     correctly handle daylight saving time.

     NOTE: On Windows the OS reports Windows timezone names (eg "Romance Standard Time"),
     which are automatically converted to the matching IANA name (eg "Europe/Paris").

    @return IANA timezone string for the local system, eg "Europe/Paris" or "Etc/UTC"
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Utilities | Timezones")
    static FString GetLocalIanaTimezone();

    /**
     Convert a UTC offset in hours to an IANA timezone string.

     NOTE: The IANA Etc/GMT sign convention is inverted: Etc/GMT+X means UTC-X.

    @param UTCOffsetHours UTC offset in hours (eg -5 for UTC-5)
    @return IANA timezone string, eg "Etc/GMT+5", "Etc/GMT-2" or "Etc/UTC"
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Utilities | Timezones")
    static FString GetCurrentUTCOffsetAsIanaTimezone(int32 UTCOffsetHours);

    /**
     Check whether a timezone string is a valid IANA timezone that LootLocker accepts.
     Note that IANA names are case-sensitive, eg "ETC/GMT" is invalid while "Etc/GMT" is valid.

    @param Timezone Timezone string to validate
    @return True if the string is a supported IANA timezone
    */
    UFUNCTION(BlueprintCallable, Category = "LootLocker Methods | Utilities | Timezones")
    static bool IsValidIanaTimezone(const FString& Timezone);
};
