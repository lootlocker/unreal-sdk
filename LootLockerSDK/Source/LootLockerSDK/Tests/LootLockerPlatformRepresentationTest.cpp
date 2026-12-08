// Copyright (c) 2021 LootLocker

#include "Runtime/Launch/Resources/Version.h"
#include "LootLockerPlatformManager.h"
#include "Misc/AutomationTest.h"

#if ENGINE_MAJOR_VERSION > 4

// ClientContext is included on purpose. The bug this spec guards against only manifests when
// UMETA(DisplayName=...) is stripped, which happens at cook time (WITH_METADATA is
// WITH_EDITORONLY_DATA). Running the spec in a packaged client therefore exercises the real
// runtime path; running it in the editor does not, because there the metadata is present and the
// old reflection-based implementation would produce the same strings as the table.
BEGIN_DEFINE_SPEC(
    FLootLockerPlatformRepresentationSpec,
    "LootLocker.PlatformRepresentation",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)
END_DEFINE_SPEC(FLootLockerPlatformRepresentationSpec)

void FLootLockerPlatformRepresentationSpec::Define()
{
    Describe("Platform representation", [this]()
    {
        It("GetFriendlyPlatformString_ReturnsDisplayNameWithoutEnumMetadata", [this]()
        {
            // These are the values the SDK returned in the editor before the friendly string was
            // resolved from a table. A packaged build used to fall back to the enumerator name
            // ("WhiteLabel", "PlayStationNetwork", ...) because UMETA(DisplayName=...) is
            // editor-only data.
            TestEqual("WhiteLabel", FLootLockerPlatformRepresentation(ELootLockerPlatform::WhiteLabel).GetFriendlyPlatformString(), FString(TEXT("White Label")));
            TestEqual("PlayStationNetwork", FLootLockerPlatformRepresentation(ELootLockerPlatform::PlayStationNetwork).GetFriendlyPlatformString(), FString(TEXT("PlayStation Network")));
            TestEqual("NintendoSwitch", FLootLockerPlatformRepresentation(ELootLockerPlatform::NintendoSwitch).GetFriendlyPlatformString(), FString(TEXT("Nintendo Switch Online")));
            TestEqual("AmazonLuna", FLootLockerPlatformRepresentation(ELootLockerPlatform::AmazonLuna).GetFriendlyPlatformString(), FString(TEXT("Amazon Luna")));
            TestEqual("AppleSignIn", FLootLockerPlatformRepresentation(ELootLockerPlatform::AppleSignIn).GetFriendlyPlatformString(), FString(TEXT("Apple Sign In")));
            TestEqual("AppleGameCenter", FLootLockerPlatformRepresentation(ELootLockerPlatform::AppleGameCenter).GetFriendlyPlatformString(), FString(TEXT("Apple Game Center")));
            TestEqual("Remote", FLootLockerPlatformRepresentation(ELootLockerPlatform::Remote).GetFriendlyPlatformString(), FString(TEXT("Remote Session")));
            TestEqual("GooglePlayGames", FLootLockerPlatformRepresentation(ELootLockerPlatform::GooglePlayGames).GetFriendlyPlatformString(), FString(TEXT("Google Play Games")));
            TestEqual("LastValue", FLootLockerPlatformRepresentation(ELootLockerPlatform::LastValue).GetFriendlyPlatformString(), FString(TEXT("N/A")));
        });

        It("GetFriendlyPlatformString_IsNeverEmpty", [this]()
        {
            for (int32 Value = 0; Value < static_cast<int32>(ELootLockerPlatform::LastValue); ++Value)
            {
                const ELootLockerPlatform Platform = static_cast<ELootLockerPlatform>(Value);
                const FString Friendly = FLootLockerPlatformRepresentation(Platform).GetFriendlyPlatformString();
                TestFalse(FString::Printf(TEXT("platform %d must have a friendly string"), Value), Friendly.IsEmpty());
            }
        });

        It("PlatformString_IsTheCanonicalApiIdentifier", [this]()
        {
            // The identifier is the stable contract callers should store and compare.
            TestEqual("WhiteLabel", ULootLockerPlatforms::GetPlatformRepresentationForPlatform(ELootLockerPlatform::WhiteLabel).PlatformString, FString(TEXT("white_label_login")));
            TestEqual("PlayStationNetwork", ULootLockerPlatforms::GetPlatformRepresentationForPlatform(ELootLockerPlatform::PlayStationNetwork).PlatformString, FString(TEXT("psn")));
            TestEqual("GooglePlayGames", ULootLockerPlatforms::GetPlatformRepresentationForPlatform(ELootLockerPlatform::GooglePlayGames).PlatformString, FString(TEXT("google_play_games")));
            TestEqual("Remote", ULootLockerPlatforms::GetPlatformRepresentationForPlatform(ELootLockerPlatform::Remote).PlatformString, FString(TEXT("remote")));
        });

#if WITH_EDITOR
        It("GetFriendlyPlatformString_MatchesTheDeclaredDisplayNameMetadata", [this]()
        {
            // The table is hand-maintained, so it can drift from the enum. In the editor the
            // declared UMETA(DisplayName=...) is readable, which makes it the reference the table
            // must agree with. This is the drift guard; it is editor-only by definition, because
            // the metadata it compares against does not exist in a packaged build.
            const UEnum* Enum = StaticEnum<ELootLockerPlatform>();
            if (!TestNotNull("ELootLockerPlatform is reflected", Enum))
            {
                return;
            }

            for (int32 Value = 0; Value < static_cast<int32>(ELootLockerPlatform::LastValue); ++Value)
            {
                const ELootLockerPlatform Platform = static_cast<ELootLockerPlatform>(Value);
                const FString Declared = Enum->GetDisplayNameTextByValue(Value).ToString();
                const FString Friendly = FLootLockerPlatformRepresentation(Platform).GetFriendlyPlatformString();

                TestEqual(FString::Printf(TEXT("friendly string for %s must match its DisplayName metadata"), *Enum->GetNameStringByValue(Value)), Friendly, Declared);
            }
        });
#endif
    });
}

#endif
