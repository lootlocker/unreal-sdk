// Copyright (c) 2021 LootLocker

#include "Runtime/Launch/Resources/Version.h"
#include "LootLockerSDK/Private/Utils/LootLockerUtilities.h"
#include "Misc/AutomationTest.h"

#if ENGINE_MAJOR_VERSION > 4

BEGIN_DEFINE_SPEC(
    FLootLockerRedactionSpec,
    "LootLocker.Redaction",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
END_DEFINE_SPEC(FLootLockerRedactionSpec)

void FLootLockerRedactionSpec::Define()
{
    Describe("Credential redaction", [this]()
    {
        It("CarriesCredential_CoversEveryDoorThatTakesOrAnswersWithACredential", [this]()
        {
            // The publisher-account doors take an email and a password and answer with a session token.
            TestTrue("publisher account signup", LootLockerUtilities::CarriesCredential(TEXT("publisher-account/v1/signup")));
            TestTrue("publisher account login", LootLockerUtilities::CarriesCredential(TEXT("publisher-account/v1/login")));
            TestTrue("publisher account magic link", LootLockerUtilities::CarriesCredential(TEXT("publisher-account/v1/magic-link/request")));
            TestTrue("publisher account exchange", LootLockerUtilities::CarriesCredential(TEXT("publisher-account/v1/session/exchange")));

            // The existing auth doors take the same kind of body and answer with a session token.
            TestTrue("white label signup", LootLockerUtilities::CarriesCredential(TEXT("white-label-login/sign-up")));
            TestTrue("white label login", LootLockerUtilities::CarriesCredential(TEXT("white-label-login/login")));
            TestTrue("white label password reset", LootLockerUtilities::CarriesCredential(TEXT("white-label-login/request-reset-password")));
            TestTrue("start session", LootLockerUtilities::CarriesCredential(TEXT("v2/session")));
            TestTrue("guest session", LootLockerUtilities::CarriesCredential(TEXT("v2/session/guest")));
            TestTrue("steam session", LootLockerUtilities::CarriesCredential(TEXT("session/steam")));
            TestTrue("psn session", LootLockerUtilities::CarriesCredential(TEXT("session/psn-v3/v1/login")));
        });

        It("CarriesCredential_LeavesDoorsWithoutACredentialAlone", [this]()
        {
            TestFalse("empty", LootLockerUtilities::CarriesCredential(TEXT("")));
            TestFalse("game info", LootLockerUtilities::CarriesCredential(TEXT("game/info/v1")));
            TestFalse("player inventory", LootLockerUtilities::CarriesCredential(TEXT("player/inventory")));
        });

        It("RedactCredentialFieldsForLogging_RemovesEveryCredentialField", [this]()
        {
            // Given: a signup body and a session answer, the two shapes that carry a credential.
            const FString RequestBody = TEXT(R"({"game_api_key":"dev_abc123","development_mode":true,"email":"player@example.com","password":"long-enough-password"})");
            const FString ResponseBody = TEXT(R"({"token":"pub-token","publisher_id":42,"scope_kind":"publisher","scope_id":42})");

            // When
            const FString RedactedRequest = LootLockerUtilities::RedactCredentialFieldsForLogging(RequestBody);
            const FString RedactedResponse = LootLockerUtilities::RedactCredentialFieldsForLogging(ResponseBody);

            // Then: the values are gone, the shape is kept so a log still shows which fields were sent.
            TestFalse("key gone", RedactedRequest.Contains(TEXT("dev_abc123")));
            TestFalse("email gone", RedactedRequest.Contains(TEXT("player@example.com")));
            TestFalse("password gone", RedactedRequest.Contains(TEXT("long-enough-password")));
            TestTrue("key shape kept", RedactedRequest.Contains(TEXT("\"game_api_key\":\"[redacted]\"")));
            TestTrue("email shape kept", RedactedRequest.Contains(TEXT("\"email\":\"[redacted]\"")));
            TestTrue("password shape kept", RedactedRequest.Contains(TEXT("\"password\":\"[redacted]\"")));

            TestFalse("token gone", RedactedResponse.Contains(TEXT("pub-token")));
            TestTrue("token shape kept", RedactedResponse.Contains(TEXT("\"token\":\"[redacted]\"")));
            TestTrue("non credential kept", RedactedResponse.Contains(TEXT("\"publisher_id\":42")));
        });

        It("RedactCredentialFieldsForLogging_LeavesABodyWithoutCredentialsAlone", [this]()
        {
            // Given: a body that carries no credential field.
            const FString Json = TEXT(R"({"game_id":1234,"is_new":true})");

            // When
            const FString Redacted = LootLockerUtilities::RedactCredentialFieldsForLogging(Json);

            // Then
            TestEqual("untouched", Redacted, Json);
        });
    });
}

#endif
