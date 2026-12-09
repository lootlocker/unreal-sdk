// Copyright (c) 2021 LootLocker

#include "GameAPI/LootLockerRemoteSessionRequestHandler.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "LootLockerSDK.h"
#include "LootLockerGameEndpoints.h"
#include "LootLockerPlatformManager.h"
#include "LootLockerStateData.h"
#include "Utils/LootLockerUtilities.h"
#include "LootLockerLogger.h"
#include "Misc/Base64.h"
#include "GameAPI/LootLockerMiscellaneousRequestHandler.h"
#include "GameAPI/LootLockerConnectedAccountsRequestHandler.h"
#if ENGINE_MAJOR_VERSION >= 5
#include <ImageUtils.h>
#endif

TMap<FString, FLootLockerRemoteSessionProcess> ULootLockerRemoteSessionRequestHandler::RemoteSessionProcesses = TMap<FString, FLootLockerRemoteSessionProcess>();

static FString GetProviderUrlParam(ELootLockerAccountProvider Provider)
{
	if (Provider == ELootLockerAccountProvider::Guest)
	{
		return TEXT("");
	}
	FString ProviderStr = ULootLockerEnumUtils::GetEnum(TEXT("ELootLockerAccountProvider"), static_cast<int32>(Provider)).ToLower();
	ProviderStr.ReplaceInline(TEXT(" "), TEXT("_"));
	return ProviderStr;
}

FLootLockerRemoteSessionProcess::FLootLockerRemoteSessionProcess(const float _PollingIntervalSeconds, 
                                                                 float timeOutAfterMinutes)
	: LeasingProcessTimeoutTime(FDateTime::UtcNow() + FTimespan::FromMinutes(timeOutAfterMinutes)),
	PollingIntervalSeconds(_PollingIntervalSeconds),
	LastUpdatedAt(FDateTime::UtcNow())
{
}


void ULootLockerRemoteSessionRequestHandler::CancelRemoteSessionProcess(const FString& ProcessID)
{
	// Cancellation takes effect synchronously: the process is dropped and its completion is
	// delivered before this returns, so a stale Cancelled can never arrive while a later
	// session is running.
	FLootLockerRemoteSessionProcess* _processPtr = RemoteSessionProcesses.Find(ProcessID);
	if (nullptr == _processPtr)
	{
		return;
	}

	const FLootLockerStartRemoteSessionResponseDelegate OnComplete = _processPtr->OnComplete;
	KillProcess(ProcessID);

	FLootLockerStartRemoteSessionResponse CanceledResponse;
	CanceledResponse.Lease_Status = ELootLockerRemoteSessionLeaseStatus::Cancelled;
	CanceledResponse.success = false;
	OnComplete.ExecuteIfBound(CanceledResponse);
}

FString ULootLockerRemoteSessionRequestHandler::StartRemoteSession(
	ELootLockerRemoteSessionLeaseIntent Intent,
	const FLootLockerLeaseRemoteSessionResponseDelegate& RemoteSessionLeaseInformation,
	const FLootLockerRemoteSessionStatusPollingResponseDelegate& RemoteSessionLeaseStatusUpdate,
	const FLootLockerStartRemoteSessionResponseDelegate& OnComplete,
	float PollingIntervalSeconds,
	float TimeOutAfterMinutes,
	const FString& ForPlayerWithUlid,
	ELootLockerAccountProvider Provider,
	const FOnRemoteSessionProcessRegistered& OnProcessRegistered)
{
	// The login is a configuration time decision, so it is read here rather than
	// asked for at every call site. An unset scope names no login.
	const FLootLockerPublisherAccountScope Scope = GetDefault<ULootLockerConfig>()->PublisherAccountScope;
	return StartRemoteSessionWithLogin(
		Scope.Kind,
		Scope.Kind == ELootLockerPublisherAccountScopeKind::franchise ? Scope.Scope_id : 0,
		Intent,
		RemoteSessionLeaseInformation,
		RemoteSessionLeaseStatusUpdate,
		OnComplete,
		PollingIntervalSeconds,
		TimeOutAfterMinutes,
		ForPlayerWithUlid,
		Provider,
		OnProcessRegistered);
}

FString ULootLockerRemoteSessionRequestHandler::StartRemoteSessionWithLogin(
	ELootLockerPublisherAccountScopeKind LoginKind,
	int64 LoginScopeId,
	ELootLockerRemoteSessionLeaseIntent Intent,
	const FLootLockerLeaseRemoteSessionResponseDelegate& RemoteSessionLeaseInformation,
	const FLootLockerRemoteSessionStatusPollingResponseDelegate& RemoteSessionLeaseStatusUpdate,
	const FLootLockerStartRemoteSessionResponseDelegate& OnComplete,
	float PollingIntervalSeconds,
	float TimeOutAfterMinutes,
	const FString& ForPlayerWithUlid,
	ELootLockerAccountProvider Provider,
	const FOnRemoteSessionProcessRegistered& OnProcessRegistered)
{
	// A scope id belongs to a franchise login only. Carrying a stale one onto the
	// publisher login would be refused by the backend.
	if (LoginKind != ELootLockerPublisherAccountScopeKind::franchise)
	{
		LoginScopeId = 0;
	}
	// A new session supersedes any ongoing one. The new process is registered first so that a
	// superseded callback which synchronously starts another session cannot leave two processes
	// running: the nested start supersedes this one in turn.
	FString ProcessID = FGuid::NewGuid().ToString();
	const FLootLockerRemoteSessionProcess NewRemoteSessionProcess(PollingIntervalSeconds, TimeOutAfterMinutes);
	RemoteSessionProcesses.Add(ProcessID, NewRemoteSessionProcess);
	RemoteSessionProcesses[ProcessID].LoginKind = LoginKind;
	RemoteSessionProcesses[ProcessID].OnComplete = OnComplete;

	// Hand the id back before any superseded process is notified. Those notifications run user
	// callbacks synchronously, and a callback that starts a session of its own cancels this
	// process, so the caller has to know its id before that can happen.
	OnProcessRegistered.ExecuteIfBound(ProcessID);

	// The old processes are dropped and notified before this one starts polling, so their
	// completions can never be mistaken for a result of the session started here.
	if (RemoteSessionProcesses.Num() > 1)
	{
		TArray<FString> SupersededProcessIDs;
		RemoteSessionProcesses.GetKeys(SupersededProcessIDs);
		for (const FString& SupersededProcessID : SupersededProcessIDs)
		{
			if (SupersededProcessID != ProcessID)
			{
				CancelRemoteSessionProcess(SupersededProcessID);
			}
		}
	}

	if (!RemoteSessionProcesses.Contains(ProcessID))
	{
		// A superseded callback started a session of its own, which superseded this one.
		return ProcessID;
	}

	ULootLockerMiscellaneousRequestHandler::GetGameInfo(FGameInfoResponseDelegate::CreateLambda([
			Intent, 
			ForPlayerWithUlid, 
			RemoteSessionLeaseInformation,
			RemoteSessionLeaseStatusUpdate,
			OnComplete,
			ProcessID,
			Provider,
			LoginKind,
			LoginScopeId](const FLootLockerGameInfoResponse& GameInfoResponse) 
	{
		if(!GameInfoResponse.success) {
				FLootLockerRemoteSessionProcess* _processPtr = RemoteSessionProcesses.Find(ProcessID);
				if (nullptr == _processPtr)
				{
					return;
				}
				KillProcess(ProcessID);
				{
					FLootLockerLeaseRemoteSessionResponse Response;
					Response.success = GameInfoResponse.success;
					Response.FullTextFromServer = GameInfoResponse.FullTextFromServer;
					Response.StatusCode = GameInfoResponse.StatusCode;
					Response.ErrorData = GameInfoResponse.ErrorData;
					Response.Context = GameInfoResponse.Context;
					Response.Status = ELootLockerRemoteSessionLeaseStatus::Failed;
					RemoteSessionLeaseInformation.ExecuteIfBound(Response);
				}
				return;
		}
		LeaseRemoteSession(
			GameInfoResponse.Info.Title_id,
			GameInfoResponse.Info.Environment_id,
			Intent,
			ForPlayerWithUlid, 
			LLAPI<FLootLockerLeaseRemoteSessionResponse>::FResponseInspectorCallback::CreateLambda(
				[RemoteSessionLeaseInformation,
					RemoteSessionLeaseStatusUpdate,
					OnComplete,
					ProcessID,
					LoginKind,
					LoginScopeId](const FLootLockerLeaseRemoteSessionResponse& LeaseResponse)
				{
					FLootLockerRemoteSessionProcess* _processPtr = RemoteSessionProcesses.Find(ProcessID);
					if (nullptr == _processPtr)
					{
						return;
					}

					if (!LeaseResponse.success)
					{
						// Tear down before the callback: the callback is user code and may start a
						// new session, which would otherwise complete this process a second time.
						KillProcess(ProcessID);
						FLootLockerLeaseRemoteSessionResponse FailedResponse;
						FailedResponse.success = LeaseResponse.success;
						FailedResponse.FullTextFromServer = LeaseResponse.FullTextFromServer;
						FailedResponse.StatusCode = LeaseResponse.StatusCode;
						FailedResponse.ErrorData = LeaseResponse.ErrorData;
						FailedResponse.Context = LeaseResponse.Context;
						FailedResponse.Status = LeaseResponse.Status;
						RemoteSessionLeaseInformation.ExecuteIfBound(FailedResponse);
						return;
					}

					RemoteSessionLeaseInformation.ExecuteIfBound(LeaseResponse);

					// The callback may have cancelled or superseded this process.
					FLootLockerRemoteSessionProcess* _processAfterCallbackPtr = RemoteSessionProcesses.Find(ProcessID);
					if (nullptr == _processAfterCallbackPtr)
					{
						return;
					}
					FLootLockerRemoteSessionProcess& _process = *_processAfterCallbackPtr;
					_process.LeaseCode = LeaseResponse.Code;
					_process.LeaseNonce = LeaseResponse.Nonce;
					_process.LastUpdatedAt = FDateTime::UtcNow();
					_process.LastUpdatedStatus = LeaseResponse.Status;
					ContinualPollingAction(ProcessID, RemoteSessionLeaseStatusUpdate, OnComplete);
				}),
			Provider,
			LoginKind,
			LoginScopeId);
			
		}));
	return ProcessID;
}

FString ULootLockerRemoteSessionRequestHandler::RefreshRemoteSession(const FString& RefreshToken, const FLootLockerRefreshRemoteSessionResponseDelegate& OnComplete)
{
	const ULootLockerConfig* config = GetDefault<ULootLockerConfig>();
	FLootLockerRefreshRemoteSessionRequest AuthRequest;
	AuthRequest.game_api_key = config->LootLockerGameKey;
	AuthRequest.game_version = config->GameVersion;
	AuthRequest.refresh_token = RefreshToken;

	// A refresh keeps the platform the session was started with, so a publisher
	// account session is not silently rewritten as a remote session on refresh.
	ELootLockerPlatform PlatformForRefresh = ELootLockerPlatform::Remote;
	{
		const TSharedPtr<FLootLockerPlayerData> ExistingPlayerData = ULootLockerStateData::GetStateForPlayerOrDefaultFromCache();
		if (ExistingPlayerData.IsValid() && ExistingPlayerData->CurrentPlatform.Platform != ELootLockerPlatform::None)
		{
			PlatformForRefresh = ExistingPlayerData->CurrentPlatform.Platform;
		}
	}

	return LLAPI<FLootLockerRefreshRemoteSessionResponse>::CallAPI(AuthRequest, ULootLockerGameEndpoints::RefreshRemoteSessionEndpoint, { }, EmptyQueryParams, FLootLockerPlayerData(), OnComplete, LLAPI<FLootLockerRefreshRemoteSessionResponse>::FResponseInspectorCallback::CreateLambda([PlatformForRefresh](const FLootLockerRefreshRemoteSessionResponse& Response)
		{
			if (Response.success)
			{
				FLootLockerPlayerData NewPlayerData = FLootLockerPlayerData::Create(Response.session_token, Response.Refresh_token, Response.player_identifier, Response.player_ulid, Response.public_uid, Response.player_name, "", "", ULootLockerPlatforms::GetPlatformRepresentationForPlatform(PlatformForRefresh), FDateTime::Now().ToString(), Response.player_created_at);
				ULootLockerStateData::SavePlayerData(NewPlayerData);
			}
		}));

}

FString ULootLockerRemoteSessionRequestHandler::ContinualPollingAction(const FString& ProcessID,
                                                                    const FLootLockerRemoteSessionStatusPollingResponseDelegate& RemoteSessionLeaseStatusUpdate,
                                                                    const FLootLockerStartRemoteSessionResponseDelegate& OnComplete)
{
	const FLootLockerRemoteSessionProcess* _processPtr = RemoteSessionProcesses.Find(ProcessID);
	if (nullptr == _processPtr)
	{
		return "";
	}
	const FLootLockerRemoteSessionProcess& _process = *_processPtr;

	// Are we timed out?
	if (_process.LeasingProcessTimeoutTime <= FDateTime::UtcNow())
	{
		FLootLockerStartRemoteSessionResponse TimedOutResponse;
		TimedOutResponse.Lease_Status = ELootLockerRemoteSessionLeaseStatus::Timed_out;
		TimedOutResponse.success = false;
		KillProcess(ProcessID);
		OnComplete.ExecuteIfBound(TimedOutResponse);
		return "";
	}

	// Get the latest state of the process
	return StartRemoteSession(_process.LeaseCode, _process.LeaseNonce, LLAPI<FLootLockerStartRemoteSessionResponse>::FResponseInspectorCallback::CreateLambda([RemoteSessionLeaseStatusUpdate, OnComplete, ProcessID](FLootLockerStartRemoteSessionResponse& RemoteSessionResponse)
		{
			FLootLockerRemoteSessionProcess* _innerProcessPtr = RemoteSessionProcesses.Find(ProcessID);
			if (nullptr == _innerProcessPtr)
			{
				return;
			}
			FLootLockerRemoteSessionProcess& _innerProcess = *_innerProcessPtr;

			auto _scheduleNextPoll = [RemoteSessionLeaseStatusUpdate, OnComplete](FTimerHandle& TimerHandle, const float& timeToNextPoll, const FString& ProcessID) {
				FTimerDelegate TimerDelegate;
				TimerDelegate.BindLambda([RemoteSessionLeaseStatusUpdate, OnComplete, ProcessID]()
					{
						ContinualPollingAction(ProcessID, RemoteSessionLeaseStatusUpdate, OnComplete);
					});

				SetTimer(TimerHandle, TimerDelegate, timeToNextPoll);
				};

			if (!RemoteSessionResponse.success)
			{
				// Check if it's a recoverable error and if so, schedule poller again
				if (RemoteSessionResponse.StatusCode >= 500 && RemoteSessionResponse.StatusCode <= 599 && _innerProcess.Retries <= _innerProcess.RetryLimit)
				{
					_innerProcess.Retries++;
					_scheduleNextPoll(_innerProcess.RemoteSessionProcessTimerHandle, _innerProcess.PollingIntervalSeconds, ProcessID);
					return;
				}

				// Non recoverable error, fail process
				RemoteSessionResponse.Lease_Status = ELootLockerRemoteSessionLeaseStatus::Failed;
				KillProcess(ProcessID);
				OnComplete.ExecuteIfBound(RemoteSessionResponse);
				return;
			}

			// Check if process is completed
			if (ELootLockerRemoteSessionLeaseStatus::Authorized == RemoteSessionResponse.Lease_Status)
			{
				if (!RemoteSessionResponse.player_ulid.IsEmpty())
				{
					FLootLockerPlayerData NewPlayerData = FLootLockerPlayerData::Create(RemoteSessionResponse.session_token, RemoteSessionResponse.Refresh_token, RemoteSessionResponse.player_identifier, RemoteSessionResponse.player_ulid, RemoteSessionResponse.public_uid, RemoteSessionResponse.player_name, "", "", ULootLockerPlatforms::GetPlatformRepresentationForPlatform(ELootLockerPlatform::Remote), FDateTime::Now().ToString(), RemoteSessionResponse.player_created_at);
					ULootLockerStateData::SavePlayerData(NewPlayerData);					
				}
				KillProcess(ProcessID);
				OnComplete.ExecuteIfBound(RemoteSessionResponse);
				return;
			}

			// Trigger update callback and reschedule poller
			FLootLockerRemoteSessionStatusPollingResponse UpdateResponse;
			UpdateResponse.Lease_status = RemoteSessionResponse.Lease_Status;
			UpdateResponse.FullTextFromServer = RemoteSessionResponse.FullTextFromServer;
			UpdateResponse.StatusCode = RemoteSessionResponse.StatusCode;
			UpdateResponse.success = RemoteSessionResponse.success;
			UpdateResponse.ErrorData = RemoteSessionResponse.ErrorData;
			RemoteSessionLeaseStatusUpdate.ExecuteIfBound(UpdateResponse);

			// The callback is user code and may have cancelled or superseded this process, which
			// would leave _innerProcess dangling. Re-find it before touching it again.
			FLootLockerRemoteSessionProcess* _processAfterUpdatePtr = RemoteSessionProcesses.Find(ProcessID);
			if (nullptr == _processAfterUpdatePtr)
			{
				return;
			}
			FLootLockerRemoteSessionProcess& _processAfterUpdate = *_processAfterUpdatePtr;
			_processAfterUpdate.LastUpdatedAt = FDateTime::UtcNow();
			_processAfterUpdate.LastUpdatedStatus = UpdateResponse.Lease_status;
			_scheduleNextPoll(_processAfterUpdate.RemoteSessionProcessTimerHandle, _processAfterUpdate.PollingIntervalSeconds, ProcessID);
		}));
}

void ULootLockerRemoteSessionRequestHandler::KillProcess(const FString& ProcessID)
{
	FLootLockerRemoteSessionProcess* _processPtr = RemoteSessionProcesses.Find(ProcessID);
	if (nullptr == _processPtr)
	{
		return;
	}
	FLootLockerRemoteSessionProcess& _process = *_processPtr;

	ClearTimer(_process.RemoteSessionProcessTimerHandle);
	RemoteSessionProcesses.Remove(ProcessID);
}

FString ULootLockerRemoteSessionRequestHandler::LeaseRemoteSession(
    const FString& TitleId,
    const FString& EnvironmentId,
    ELootLockerRemoteSessionLeaseIntent Intent,
    const FString& ForPlayerWithUlid,
    const LLAPI<FLootLockerLeaseRemoteSessionResponse>::FResponseInspectorCallback& OnCompleteCallback,
    ELootLockerAccountProvider Provider,
    const ELootLockerPublisherAccountScopeKind LoginKind,
    const int64 LoginScopeId)
{
	FLootLockerEndPoints Endpoint = ULootLockerGameEndpoints::LeaseRemoteSessionEndpoint;
	FLootLockerPlayerData UserData = FLootLockerPlayerData();
	if (Intent == ELootLockerRemoteSessionLeaseIntent::link)
	{
		Endpoint = ULootLockerGameEndpoints::LeaseRemoteSessionForLinkingEndpoint;
		const TSharedPtr<FLootLockerPlayerData> GetStateForPlayerOrDefaultFromCache = ULootLockerStateData::GetStateForPlayerOrDefaultFromCache(ForPlayerWithUlid);
		if (GetStateForPlayerOrDefaultFromCache.IsValid())
		{
			UserData = *GetStateForPlayerOrDefaultFromCache;
		}
		else 
		{
			UserData = FLootLockerPlayerData();
		}
	}
    FLootLockerLeaseRemoteSessionRequest RequestBody;
    RequestBody.Title_id = TitleId;
    RequestBody.Environment_id = EnvironmentId;
	const ULootLockerConfig* config = GetDefault<ULootLockerConfig>();
	RequestBody.Game_version = config ? config->GameVersion : TEXT("");
	const FString ProviderStr = GetProviderUrlParam(Provider);
	if (!ProviderStr.IsEmpty())
	{
		RequestBody.Providers.Add(ProviderStr);
	}
	RequestBody.Login_kind = LoginKind;
	RequestBody.Login_scope_id = LoginScopeId;

	// The lease body is serialized by hand rather than through LLAPI::CallAPI, because that path writes
	// every member including defaults: an unset scope would go out as "login_kind": "not_set", which the
	// server refuses with a 400. An unset scope has to send neither field, so the body is built as a JSON
	// object and the two keys are removed when they name nothing.
	//
	// The keys are lower case because FJsonObjectConverter::StandardizeCase lowercases the first
	// character of every property name, so the serialized field is "login_kind", not "Login_kind".
	const TSharedRef<FJsonObject> JsonObject = LootLockerUtilities::UStructToJsonObject(RequestBody);
	if (LoginKind == ELootLockerPublisherAccountScopeKind::not_set)
	{
		JsonObject->RemoveField(TEXT("login_kind"));
	}
	if (LoginScopeId == 0)
	{
		JsonObject->RemoveField(TEXT("login_scope_id"));
	}

	FString ContentString = LootLockerUtilities::FStringFromJsonObject(JsonObject);
	return LLAPI<FLootLockerLeaseRemoteSessionResponse>::CallAPIUsingRawJSON(ContentString, Endpoint, {}, {}, UserData, OnCompleteCallback);
}

FString ULootLockerRemoteSessionRequestHandler::StartRemoteSession(const FString& LeaseCode, const FString& LeaseNonce, const LLAPI<FLootLockerStartRemoteSessionResponse>::FResponseInspectorCallback& OnCompleteCallback)
{
	const auto* config = GetDefault<ULootLockerConfig>();
	return LLAPI<FLootLockerStartRemoteSessionResponse>::CallAPI(FLootLockerStartRemoteSessionRequest{ config->LootLockerGameKey, config->GameVersion, LeaseCode, LeaseNonce }, ULootLockerGameEndpoints::StartRemoteSessionEndpoint, {}, {}, FLootLockerPlayerData(), OnCompleteCallback);
}

void ULootLockerRemoteSessionRequestHandler::SetTimer(FTimerHandle TimerHandle, const FTimerDelegate& BaseDelegate, float TimeToNextPoll)
{
	if (GEngine && GEngine->GameViewport && GEngine->GameViewport->GetWorld()) {
		GEngine->GameViewport->GetWorld()->GetTimerManager().SetTimer(TimerHandle, BaseDelegate, TimeToNextPoll, false);
	}
}

void ULootLockerRemoteSessionRequestHandler::ClearTimer(FTimerHandle TimerHandle)
{
	if (GEngine && GEngine->GameViewport && GEngine->GameViewport->GetWorld()) {
		GEngine->GameViewport->GetWorld()->GetTimerManager().SetTimer(TimerHandle, -1.0f, false);
	}
}

void ULootLockerAsyncStartRemoteSession::HandleLeaseProcessStarted(const FLootLockerLeaseRemoteSessionResponse& LeaseProcessStartedResponse)
{
	if (!LeaseProcessStartedResponse.success)
	{
		OnProcessFailed.Broadcast(LeaseProcessID, LeaseData, false, "", "", FLootLockerRemoteSessionPlayerData(), static_cast<FLootLockerResponse>(LeaseProcessStartedResponse));
		SetReadyToDestroy();
		return;
	}

	UTexture2D* Texture = nullptr;
#if ENGINE_MAJOR_VERSION >= 5
	TArray<uint8> DecodedBytes;
    FBase64::Decode(LeaseProcessStartedResponse.Redirect_url_qr_base64, DecodedBytes);
    if (DecodedBytes.Num() > 0)
    {
        Texture = FImageUtils::ImportBufferAsTexture2D(DecodedBytes);
    }
#endif

	LeaseData = FLootLockerRemoteSessionLeaseData{
		LeaseProcessStartedResponse.Code,
		LeaseProcessStartedResponse.Nonce,
		LeaseProcessStartedResponse.Redirect_url,
		LeaseProcessStartedResponse.Redirect_url_qr_base64,
		Texture,
		LeaseProcessStartedResponse.Display_url
	};
	OnProcessStarted.Broadcast(LeaseProcessID, LeaseData, false, "", "", FLootLockerRemoteSessionPlayerData(), static_cast<FLootLockerResponse>(LeaseProcessStartedResponse));
}

void ULootLockerAsyncStartRemoteSession::HandleLeaseProcessUpdate(const FLootLockerRemoteSessionStatusPollingResponse& LeaseProcessUpdateResponse)
{
	//This should only ever be reachable in cases Created, Claimed, and Verified as the other cases are called to ProcessCompleted
	switch (LeaseProcessUpdateResponse.Lease_status)
	{
		case ELootLockerRemoteSessionLeaseStatus::Created:
			FLootLockerLogger::LogVerbose(TEXT("Process Update without change from default state (Created) received"));
			break;
		case ELootLockerRemoteSessionLeaseStatus::Claimed:
			OnLeaseClaimed.Broadcast(LeaseProcessID, LeaseData, false, "", "", FLootLockerRemoteSessionPlayerData(), static_cast<FLootLockerResponse>(LeaseProcessUpdateResponse));
			break;
		case ELootLockerRemoteSessionLeaseStatus::Verified:
			OnLeaseVerified.Broadcast(LeaseProcessID, LeaseData, false, "", "", FLootLockerRemoteSessionPlayerData(), static_cast<FLootLockerResponse>(LeaseProcessUpdateResponse));
			break;
		case ELootLockerRemoteSessionLeaseStatus::Authorized:
		case ELootLockerRemoteSessionLeaseStatus::Cancelled:
		case ELootLockerRemoteSessionLeaseStatus::Timed_out:
		case ELootLockerRemoteSessionLeaseStatus::Failed:
		default:
			FLootLockerResponse Error = LootLockerResponseFactory::Error<FLootLockerResponse>(FString::Printf(TEXT("Unreachable branch was reached for remote session with lease update %d"), LeaseProcessUpdateResponse.Lease_status), LootLockerStaticRequestErrorStatusCodes::LL_ERROR_INVALID_INPUT, "N/A");
        	FLootLockerLogger::LogHttpRequest(Error, "No Headers");
			// Tear the process down before broadcasting: the broadcast is user code and may start a
			// new session or cancel this one, and either would deliver a second terminal event for
			// a process that has already failed.
			ULootLockerRemoteSessionRequestHandler::KillProcess(LeaseProcessID);
			OnProcessFailed.Broadcast(LeaseProcessID, LeaseData, false, "", "", FLootLockerRemoteSessionPlayerData(), Error);
			SetReadyToDestroy();
			break;
	}
}

void ULootLockerAsyncStartRemoteSession::HandleLeaseProcessCompleted(const FLootLockerStartRemoteSessionResponse& LeaseProcessCompletedResponse)
{
	//This should only ever be reachable in cases Authorized, Cancelled, Timed Out, and Failed as the other cases are called to ProcessUpdate
	switch (LeaseProcessCompletedResponse.Lease_Status)
	{
	case ELootLockerRemoteSessionLeaseStatus::Authorized:
		OnProcessFinished.Broadcast(
			LeaseProcessID,
			LeaseData, 
			!LeaseProcessCompletedResponse.session_token.IsEmpty(),
			LeaseProcessCompletedResponse.session_token,
			LeaseProcessCompletedResponse.Refresh_token,
			FLootLockerRemoteSessionPlayerData{
				LeaseProcessCompletedResponse.player_name,
				LeaseProcessCompletedResponse.player_id,
				LeaseProcessCompletedResponse.public_uid,
				LeaseProcessCompletedResponse.player_ulid,
				LeaseProcessCompletedResponse.seen_before,
				LeaseProcessCompletedResponse.check_grant_notifications,
				LeaseProcessCompletedResponse.check_deactivation_notifications,
				LeaseProcessCompletedResponse.xp,
				LeaseProcessCompletedResponse.level,
				LeaseProcessCompletedResponse.level_thresholds,
				LeaseProcessCompletedResponse.account_balance,
				LeaseProcessCompletedResponse.player_identifier,
				LeaseProcessCompletedResponse.player_created_at,
				LeaseProcessCompletedResponse.wallet_id,
			},
			static_cast<FLootLockerResponse>(LeaseProcessCompletedResponse));
		break;
	case ELootLockerRemoteSessionLeaseStatus::Cancelled:
		OnProcessCancelled.Broadcast(
			LeaseProcessID,
			LeaseData, 
			false,
			"",
			"",
			FLootLockerRemoteSessionPlayerData(),
			static_cast<FLootLockerResponse>(LeaseProcessCompletedResponse));
		break;
	case ELootLockerRemoteSessionLeaseStatus::Timed_out:
		OnProcessTimedOut.Broadcast(
			LeaseProcessID,
			LeaseData,
			false,
			"",
			"",
			FLootLockerRemoteSessionPlayerData(),
			static_cast<FLootLockerResponse>(LeaseProcessCompletedResponse));
		break;
	case ELootLockerRemoteSessionLeaseStatus::Failed:
		OnProcessFailed.Broadcast(
			LeaseProcessID,
			LeaseData,
			false,
			"",
			"",
			FLootLockerRemoteSessionPlayerData(),
			static_cast<FLootLockerResponse>(LeaseProcessCompletedResponse));
		break;

	case ELootLockerRemoteSessionLeaseStatus::Created:
	case ELootLockerRemoteSessionLeaseStatus::Claimed:
	case ELootLockerRemoteSessionLeaseStatus::Verified:
	default:
		FLootLockerResponse Error = LootLockerResponseFactory::Error<FLootLockerResponse>(FString::Printf(TEXT("Unreachable branch was reached for remote session with lease completed %d"), LeaseProcessCompletedResponse.Lease_Status), LootLockerStaticRequestErrorStatusCodes::LL_ERROR_INVALID_INPUT, "N/A");
		FLootLockerLogger::LogHttpRequest(Error, "No Headers");
		// Tear the process down before broadcasting: the broadcast is user code and may start a new
		// session or cancel this one, and either would deliver a second terminal event for a process
		// that has already failed.
		ULootLockerRemoteSessionRequestHandler::KillProcess(LeaseProcessID);
		OnProcessFailed.Broadcast(LeaseProcessID, LeaseData, false, "", "", FLootLockerRemoteSessionPlayerData(), Error);
		break;
	}

	SetReadyToDestroy();
}

ULootLockerAsyncStartRemoteSession* ULootLockerAsyncStartRemoteSession::AsyncStartRemoteSession(UObject* WorldContextObject, float PollingIntervalSeconds, float TimeOutAfterMinutes, ELootLockerAccountProvider Provider)
{
	ULootLockerAsyncStartRemoteSession* Action = NewObject<ULootLockerAsyncStartRemoteSession>();
	Action->PollingIntervalInSeconds = PollingIntervalSeconds;
	Action->TimeoutAfterMinutes = TimeOutAfterMinutes;
	Action->Provider = Provider;
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

ULootLockerAsyncStartRemoteSession* ULootLockerAsyncStartRemoteSession::AsyncStartRemoteSessionForLinking(UObject* WorldContextObject, FString ForPlayerWithUlid, float PollingIntervalSeconds, float TimeOutAfterMinutes, ELootLockerAccountProvider Provider)
{
	ULootLockerAsyncStartRemoteSession* Action = NewObject<ULootLockerAsyncStartRemoteSession>();
	Action->PollingIntervalInSeconds = PollingIntervalSeconds;
	Action->TimeoutAfterMinutes = TimeOutAfterMinutes;
	Action->Intent = ELootLockerRemoteSessionLeaseIntent::link;
	Action->ForPlayerWithUlid = ForPlayerWithUlid;
	Action->Provider = Provider;
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

ULootLockerAsyncStartRemoteSession* ULootLockerAsyncStartRemoteSession::AsyncStartRemoteSessionWithLogin(UObject* WorldContextObject, ELootLockerPublisherAccountScopeKind LoginKind, int64 LoginScopeId, float PollingIntervalSeconds, float TimeOutAfterMinutes, ELootLockerAccountProvider Provider)
{
	ULootLockerAsyncStartRemoteSession* Action = NewObject<ULootLockerAsyncStartRemoteSession>();
	Action->PollingIntervalInSeconds = PollingIntervalSeconds;
	Action->TimeoutAfterMinutes = TimeOutAfterMinutes;
	Action->Provider = Provider;
	Action->bNamesLogin = true;
	Action->LoginKind = LoginKind;
	Action->LoginScopeId = LoginScopeId;
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

void ULootLockerAsyncStartRemoteSession::Activate()
{
	Super::Activate();

	// A node that names no login takes the config's default, which is what the
	// plain AsyncStartRemoteSession node does. A node that names one overrides it
	// for this session only.
	//
	// The id is captured through OnProcessRegistered rather than from the return value: a
	// superseded process is notified synchronously inside the start call, and its callback may
	// start a session that cancels this one, so a terminal event could otherwise be broadcast
	// before LeaseProcessID had been assigned.
	const FOnRemoteSessionProcessRegistered OnProcessRegistered =
		FOnRemoteSessionProcessRegistered::CreateLambda(
			[this](const FString& ProcessID) { LeaseProcessID = ProcessID; });

	LeaseProcessID = bNamesLogin
		? ULootLockerRemoteSessionRequestHandler::StartRemoteSessionWithLogin(
			LoginKind,
			LoginScopeId,
			Intent,
			FLootLockerLeaseRemoteSessionResponseDelegate::CreateLambda([this](const FLootLockerLeaseRemoteSessionResponse& R) { HandleLeaseProcessStarted(R); }),
			FLootLockerRemoteSessionStatusPollingResponseDelegate::CreateLambda([this](const FLootLockerRemoteSessionStatusPollingResponse& R) { HandleLeaseProcessUpdate(R); }),
			FLootLockerStartRemoteSessionResponseDelegate::CreateLambda([this](const FLootLockerStartRemoteSessionResponse& R) { HandleLeaseProcessCompleted(R); }),
			PollingIntervalInSeconds,
			TimeoutAfterMinutes,
			ForPlayerWithUlid,
			Provider,
			OnProcessRegistered)
		: ULootLockerRemoteSessionRequestHandler::StartRemoteSession(
			Intent,
			FLootLockerLeaseRemoteSessionResponseDelegate::CreateLambda([this](const FLootLockerLeaseRemoteSessionResponse& R) { HandleLeaseProcessStarted(R); }),
			FLootLockerRemoteSessionStatusPollingResponseDelegate::CreateLambda([this](const FLootLockerRemoteSessionStatusPollingResponse& R) { HandleLeaseProcessUpdate(R); }),
			FLootLockerStartRemoteSessionResponseDelegate::CreateLambda([this](const FLootLockerStartRemoteSessionResponse& R) { HandleLeaseProcessCompleted(R); }),
			PollingIntervalInSeconds,
			TimeoutAfterMinutes,
			ForPlayerWithUlid,
			Provider,
			OnProcessRegistered);
}
