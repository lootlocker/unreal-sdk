// Copyright (c) 2021 LootLocker


#include "LootLockerPlatformManager.h"

TMap<ELootLockerPlatform, FLootLockerPlatformRepresentation> ULootLockerPlatforms::PlatformRepresentations = TMap<ELootLockerPlatform, FLootLockerPlatformRepresentation>{
        {ELootLockerPlatform::None, FLootLockerPlatformRepresentation(ELootLockerPlatform::None, "", "")}
		, {ELootLockerPlatform::Guest, FLootLockerPlatformRepresentation(ELootLockerPlatform::Guest, "guest", "guest")}
		, {ELootLockerPlatform::WhiteLabel, FLootLockerPlatformRepresentation(ELootLockerPlatform::WhiteLabel, "white_label_login", "white_label_login")}
		, {ELootLockerPlatform::Steam, FLootLockerPlatformRepresentation(ELootLockerPlatform::Steam, "steam", "steam")}
		, {ELootLockerPlatform::PlayStationNetwork, FLootLockerPlatformRepresentation(ELootLockerPlatform::PlayStationNetwork, "psn", "psn")}
		, {ELootLockerPlatform::Xbox, FLootLockerPlatformRepresentation(ELootLockerPlatform::Xbox, "xbox_one", "xbox_one")}
		, {ELootLockerPlatform::NintendoSwitch, FLootLockerPlatformRepresentation(ELootLockerPlatform::NintendoSwitch, "nintendo_switch", "nintendo_switch")}
		, {ELootLockerPlatform::AmazonLuna, FLootLockerPlatformRepresentation(ELootLockerPlatform::AmazonLuna, "amazon_luna", "amazon_luna")}
		, {ELootLockerPlatform::AppleSignIn, FLootLockerPlatformRepresentation(ELootLockerPlatform::AppleSignIn, "apple_sign_in", "apple_sign_in")}
		, {ELootLockerPlatform::Android, FLootLockerPlatformRepresentation(ELootLockerPlatform::Android, "android", "android")}
		, {ELootLockerPlatform::Google, FLootLockerPlatformRepresentation(ELootLockerPlatform::Google, "google_sign_in", "google_sign_in")}
		, {ELootLockerPlatform::Epic, FLootLockerPlatformRepresentation(ELootLockerPlatform::Epic, "epic_games", "epic_games")}
        , {ELootLockerPlatform::AppleGameCenter, FLootLockerPlatformRepresentation(ELootLockerPlatform::AppleGameCenter, "apple_game_center", "apple_game_center")}
        , {ELootLockerPlatform::Meta, FLootLockerPlatformRepresentation(ELootLockerPlatform::Meta, "meta", "meta")}
		, {ELootLockerPlatform::Remote, FLootLockerPlatformRepresentation(ELootLockerPlatform::Remote, "remote", "remote")}
		, {ELootLockerPlatform::Server, FLootLockerPlatformRepresentation(ELootLockerPlatform::Server, "server", "server")}
		, {ELootLockerPlatform::GooglePlayGames, FLootLockerPlatformRepresentation(ELootLockerPlatform::GooglePlayGames, "google_play_games", "google_play_games")}
		, {ELootLockerPlatform::Discord, FLootLockerPlatformRepresentation(ELootLockerPlatform::Discord, "discord", "discord")}
		, {ELootLockerPlatform::PublisherAccount, FLootLockerPlatformRepresentation(ELootLockerPlatform::PublisherAccount, "publisher_account", "publisher_account")}
};

FString FLootLockerPlatformRepresentation::GetFriendlyPlatformString() const
{
    // Written out explicitly rather than read back from the enum's DisplayName metadata:
    // UEnum::GetDisplayNameTextByValue() only honours UMETA(DisplayName=...) when WITH_EDITOR is
    // set (WITH_METADATA is WITH_EDITORONLY_DATA, so the metadata is stripped at cook time) and
    // silently falls back to the C++ enumerator name in a packaged build. Deriving this string
    // from metadata therefore returned "White Label" in the editor and "WhiteLabel" in a shipped
    // game. The values below are the ones the SDK has always returned in the editor.
    //
    // Keep this switch exhaustive; it has no default so that adding a member to the enum produces
    // a -Wswitch build error rather than a silently wrong string.
    switch (Platform)
    {
    case ELootLockerPlatform::None:               return TEXT("None");
    case ELootLockerPlatform::Guest:              return TEXT("Guest");
    case ELootLockerPlatform::WhiteLabel:         return TEXT("White Label");
    case ELootLockerPlatform::Steam:              return TEXT("Steam");
    case ELootLockerPlatform::PlayStationNetwork: return TEXT("PlayStation Network");
    case ELootLockerPlatform::Xbox:               return TEXT("Xbox");
    case ELootLockerPlatform::NintendoSwitch:     return TEXT("Nintendo Switch Online");
    case ELootLockerPlatform::AmazonLuna:         return TEXT("Amazon Luna");
    case ELootLockerPlatform::AppleSignIn:        return TEXT("Apple Sign In");
    case ELootLockerPlatform::Android:            return TEXT("Android");
    case ELootLockerPlatform::Google:             return TEXT("Google");
    case ELootLockerPlatform::Epic:               return TEXT("Epic Games / Epic Online Services (EOS)");
    case ELootLockerPlatform::AppleGameCenter:    return TEXT("Apple Game Center");
    case ELootLockerPlatform::Meta:               return TEXT("Meta");
    case ELootLockerPlatform::Remote:             return TEXT("Remote Session");
    case ELootLockerPlatform::Server:             return TEXT("Server");
    case ELootLockerPlatform::GooglePlayGames:    return TEXT("Google Play Games");
    case ELootLockerPlatform::Discord:            return TEXT("Discord");
    case ELootLockerPlatform::PublisherAccount:   return TEXT("Publisher Account");
    case ELootLockerPlatform::LastValue:          return TEXT("N/A");
    }
    return TEXT("");
}
